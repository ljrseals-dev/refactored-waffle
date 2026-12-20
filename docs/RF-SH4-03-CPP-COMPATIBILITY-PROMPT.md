# MASTER AUTONOMOUS ENGINEERING PROMPT
# RF-SH4-03 — C++20 Compatibility Layer, ABI Preservation & Host Verification

**Repository:** `ljrseals-dev/refactored-waffle`  
**Parent:** RF-SH4-02 — SH-4 vectorized `njIsParallelPL2PL`  
**Target:** Sega Ninja / Dreamcast SH-4 (Hitachi SH-4)  
**Primary implementation language:** C99 (production ABI)  
**Additive host language:** C++20  
**Status:** Engineering prompt; implementation is not authorized by this document alone.

---

## 1. Mission

Inspect the complete RF-SH4-02 repository and design, implement, and validate an additive C++20 compatibility layer around the existing C99 plane-parallel routine.

The C++ layer must make the routine easier to call and test from modern C++ host tools without changing the existing Sega Ninja C ABI, target calling convention, symbol name, structure layout, floating-point contract, or SH-4 fast-path selection.

**Default scope is an additive C++20 wrapper and host test harness—not a wholesale conversion of production C to C++.** Do not change the production routine's language or exported signature. A full C++ port is out of scope unless the repository owner separately authorizes it in writing.

## 2. Ground truth and required reconnaissance

Before editing, inspect and record:

- `README.md`, `Makefile`, `include/`, `src/ninja/plane_parallel.c`, all tests, engineering reports, validation matrix, and `.github/workflows/ci.yml`.
- The exact declaration and definition of `njIsParallelPL2PL`, all public types, macros, include dependencies, and symbol/linkage behavior.
- The host shim and SH-4 vector API integration, including `SHZ_VEC3_FAST_PARALLEL`, `SH4_TARGET`, `NONMATCHING`, and `SHZ_VEC3_TEST_HOOKS`.
- Existing test vectors, scalar reference oracle, boundary behavior, and current CI workflow.

Record the starting `main` SHA, working branch, source files inspected, and baseline test/CI evidence. Do not infer missing code or reconstruct deleted files from names alone. If a required source or prompt is absent, report it as missing and proceed only with evidence-backed work.

## 3. Immutable compatibility contract

Preserve the current public C contract exactly. In particular:

1. Keep the existing C99 implementation as the production implementation.
2. Keep the existing exported `njIsParallelPL2PL` declaration, C symbol, parameter types, return type, and calling convention unchanged.
3. C++ translation units must include the public C header through a valid `extern "C"` boundary. Prefer adding the conventional `#ifdef __cplusplus / extern "C" { ... }` guards to the public header only if they are absent and doing so is source- and ABI-compatible.
4. Do not rename, overload, mangle, wrap over, or replace the C entry point.
5. Do not change structure packing, alignment, field order, typedef widths, or compiler ABI flags.
6. Do not enable C++ exceptions, RTTI, STL dependencies, heap allocation, or static initialization in the Dreamcast target path.
7. Do not make the C++ wrapper a dependency of the C99/SH-4 production build.
8. Preserve the RF-SH4-02 semantic contract:
   - parallel and anti-parallel normals are parallel;
   - perpendicular normals are not parallel;
   - plane distance `d` is ignored;
   - zero, subnormal-squared, NaN, and Inf normals return `FALSE`;
   - the comparison threshold and floating-point behavior remain identical to the established C reference.
9. Preserve the existing SH-4 feature gates and scalar fallback. Never claim SH-4 instruction generation or target performance without target-toolchain/disassembly/device evidence.

## 4. C++20 layer requirements

Implement a small, header-first or otherwise minimal C++20 adapter in a clearly separated namespace (for example, `ninja::geometry`). Final names must be chosen after inspecting the actual C declarations.

The adapter must:

- Accept the existing public C types without copying them into incompatible layouts.
- Provide a thin, `noexcept` call-through to the unchanged C entry point.
- Avoid changing numeric semantics, tolerances, normalization policy, or invalid-input behavior.
- Avoid owning memory and avoid allocation.
- Avoid introducing platform headers into the public C API.
- Compile as C++20 on the host while the production implementation continues compiling as C99.
- Be optional: consumers that only use the C API must not need a C++ compiler.

If a C++ convenience type is justified, make conversions explicit and verify size/alignment/field compatibility where relevant. Do not reinterpret-cast unrelated types or rely on undefined behavior.

## 5. Build integration

Extend the Makefile additively:

- Keep existing C99 defaults and all RF-SH4-02 targets intact.
- Add a dedicated C++20 compiler variable (for example, `CXX`) and C++20 flags, without changing `CC` or the C standard.
- Add a dedicated C++ wrapper/test target and include it in an appropriate host validation target only after it is reliable.
- Link the C object compiled as C with the C++ test executable using the correct compiler-driver/linker arrangement.
- Keep SH-4 target rules independent of C++ and do not require a C++ SH-4 compiler.
- Ensure clean builds work from an empty `build/` directory.
- Preserve strict failure propagation; no `|| true`, ignored test failures, or fake success.

## 6. Required tests

Create tests that prove behavior rather than merely proving the wrapper compiles.

### C ABI / linkage tests

- Compile the public header from both C99 and C++20 translation units.
- Link a C-compiled implementation object into a C++20 test executable.
- Verify the unmangled C symbol is present using the host symbol inspection tool where available.
- Confirm the wrapper calls the existing C function and does not define a competing implementation.
- Add compile-time assertions only for properties supported by the actual public types.

### Behavioral parity tests

Run the same established input corpus through the C entry point and the C++ wrapper. Include:

- parallel normals;
- anti-parallel normals;
- perpendicular normals;
- near-threshold values on both sides of the boundary;
- zero vectors;
- subnormal-squared magnitudes;
- NaN and positive/negative infinity;
- deterministic randomized inputs with a fixed seed.

The C implementation/reference remains the oracle. Require exact boolean-result parity for every test case. Do not weaken or rewrite existing tests to make the wrapper pass.

### Toolchain checks

- Host GCC and Clang C99 builds.
- Host GCC and Clang C++20 builds where installed.
- Strict warnings with warnings treated as errors.
- ASan/UBSan where supported.
- Existing RF-SH4-02 host differential, boundary, and sanitizer tests remain passing.
- Existing SH-4 build/disassembly checks remain as-is and report `NOT RUN` when tools are unavailable.

## 7. CI requirements

Add a separate, clearly named C++20 compatibility job or matrix leg. Keep C99 host and SH-4 jobs independent.

CI must demonstrate:

- C source is compiled in C mode with the existing C standard;
- C++ adapter/tests are compiled in C++20 mode;
- mixed-language linking succeeds;
- C ABI symbol remains unmangled;
- wrapper parity tests pass;
- existing C test suites continue to pass.

Do not mark a target check as passed when it was skipped. Report host validation and target validation separately.

## 8. Documentation and evidence

Update the README and engineering report only after implementation exists. Document:

- the unchanged C API;
- the optional C++20 adapter and how to build its tests;
- which compiler versions were actually tested;
- exact commands and outcomes;
- target checks that remain `NOT RUN`.

Record base SHA, branch, head SHA, commit IDs, CI workflow run IDs, job conclusions, and test output. Distinguish **PASS**, **FAIL**, **SKIPPED**, and **NOT RUN**. Never invent benchmark numbers, SH-4 cycles, speedups, disassembly, or hardware results.

## 9. Prohibited changes

- No wholesale C-to-C++ production port.
- No changes to the public C function signature or symbol.
- No change to plane-parallel semantics or threshold.
- No speculative SH-4 assembly or unverified intrinsic substitutions.
- No changes to unrelated repositories or projects.
- No edits directly on `main`; create a new branch first.
- No force-push.
- No merge while required CI is red, missing, or tied to a different head SHA.
- Do not claim Dreamcast hardware acceptance without real hardware or a clearly identified emulator run and captured evidence.

## 10. Execution protocol

1. Reconnaissance and baseline report.
2. Design review of C/C++ boundary and ABI.
3. Implement the smallest additive adapter and tests on a new branch.
4. Run host validation locally where available.
5. Push branch and open a PR; do not merge automatically.
6. Inspect every CI job and verify it belongs to the exact PR head SHA.
7. Request review for any ABI-sensitive change.
8. Report changed files, exact commands, evidence, remaining blockers, and explicit `NOT RUN` items.

## 11. Acceptance criteria

RF-SH4-03 is complete only when:

- the original C99 implementation and C ABI are unchanged;
- C++20 can include and call the C API through the adapter;
- mixed C/C++ linking is verified;
- C++ wrapper outputs exactly match the C oracle across all required vectors;
- existing C tests and sanitizers remain green;
- CI independently validates C++20 and the original C99 path;
- documentation accurately reflects the implementation and evidence;
- the PR is open for review and no unverified target claims are made.

**Final instruction:** preserve the working RF-SH4-02 baseline. Treat ABI compatibility as a release gate, not a documentation note. If the current source cannot prove a safe C++ boundary, stop and report the blocker rather than guessing.
