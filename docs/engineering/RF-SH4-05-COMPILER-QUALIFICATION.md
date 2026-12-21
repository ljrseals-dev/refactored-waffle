# RF-SH4-05 Compiler Qualification

Status: WRITTEN — CI rerun pending.

## Required host matrix

| Compiler | Language | Required mode | RF-SH4-04 evidence |
|---|---|---|---|
| GCC 13 | C | C99 | PASS |
| Clang 18 | C | C99 | PASS |
| GCC 13 | C++ | C++20 adapter/ABI | PASS |
| Clang 18 | C++ | C++20 adapter/ABI | PASS |
| GCC 13 | C | 32-bit | FAILED due incorrect nominal-threshold test expectation |
| s390x GCC | C | big-endian cross-compile | PASS |

Prior run: GitHub Actions workflow run `50698897547`, head `e343ec5a2b2d6441356a605aa8b398026838f1b9`.

## Required flags

C99 host default:
`-std=c99 -Wall -Wextra -Wpedantic -Werror -O2 -fno-fast-math -ffp-contract=off`

C++20 adapter:
`-std=c++20 -Wall -Wextra -Wpedantic -Werror -O2`

Sanitizers:
`-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer`

Standalone UBSan and MemorySanitizer are separate invocations. Missing required compilers/dependencies fail CI instead of being counted as successful skips.

## RF-SH4-04 32-bit failure

The 32-bit test failed at the deterministic case named `cos == 0.975 exactly`. Its input is constructed from rounded float components; it is not guaranteed to represent an exact cosine of 0.975. RF-SH4-05 changes the expected result to the independent double-precision oracle evaluated on the actual stored float components. This is a test correction, not a change to the production threshold.

## RF-SH4-05 evidence

Exact compiler version output, command output, and CI run identifiers must be added after the new workflow completes. Until then, this document does not claim RF-SH4-05 compiler qualification.
