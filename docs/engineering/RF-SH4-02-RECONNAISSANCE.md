# RF-SH4-02 Reconnaissance

Repository: `ljrseals-dev/refactored-waffle`

## Verified baseline

- Default branch: `main`
- Base commit: `c36264eef246ae00c10861326c65aab1406320d3`
- Repair branch: `fix/rf-sh4-02-ci-and-sh4-skip`
- Pull request: #1, open and not merged

## Repository inventory

The RF-SH4-02 source, host tests, workflow, headers, and engineering documents are present. The repair branch restores `tests/bench_model.c` as an explanatory stub and restores the `make model` target.

## Reconciled inconsistencies

- Host test targets propagate failures; no `|| true` success masking is used.
- The historical fabricated cycle estimator is not restored. The current `bench_model.c` prints NOT RUN and emits no estimates.
- The host benchmark is explicitly HOST-ONLY.
- The SH-4 build/disassembly targets report NOT RUN when the required toolchain/object is unavailable.
- The C99 production entry point is retained to preserve the Sega Ninja C ABI.

## Blocker register

| # | Blocker | Status |
|---|---|---|
| 1 | SH-4 compiler and SDK headers unavailable in this validation environment | NOT RUN |
| 2 | Dreamcast hardware or cycle-tracing emulator unavailable | NOT RUN |
| 3 | FIPR/FSRRA disassembly for the current head | NOT RUN |
| 4 | CI for the current repair head | NOT RUN / no run reported |
| 5 | C++ migration scope not specified; changing the exported C ABI would be unsafe | CLARIFICATION REQUIRED |
