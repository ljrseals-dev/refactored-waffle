# RF-SH4-02 Validation Matrix

| # | Gate | Current status | Evidence / limitation |
|---|---|---|---|
| 1 | Repository reconnaissance | UPDATED | Main baseline and repair branch recorded |
| 2 | SH4ZAM API verified against target SDK headers | PARTIAL | Earlier API assumptions remain unverified |
| 3 | Scalar behavior documented | WRITTEN | Original scalar path retained |
| 4 | Experimental fast path | WRITTEN | Target compile not demonstrated |
| 5 | 1M randomized differential suite | PREVIOUS HOST PASS | Does not validate latest repair head |
| 6 | Boundary sweep | PREVIOUS HOST PASS | Does not validate latest repair head |
| 7 | Makefile failure propagation | WRITTEN | Test commands propagate nonzero exits |
| 8 | GCC and Clang | PASS on c5a9181 | CI run #9: GCC and Clang host jobs passed |
| 9 | ASan and UBSan | PASS on c5a9181 | CI run #9 sanitizer job passed |
| 10 | SH-4 cross-compilation | NOT RUN | Toolchain/SDK evidence unavailable |
| 11 | FIPR and FSRRA disassembly | NOT RUN | No verified object/disassembly |
| 12 | Dreamcast/emulator benchmark | NOT RUN | No target measurements |
| 13 | CI for c5a9181 | PASS | Run #9; later CI workflow step change awaits its own run |
| 14 | Independent review | NOT RUN | |
| 15 | Draft PR | OPEN, NOT MERGED | PR #1 |
| 16 | Honest model stub restored | WRITTEN | Emits no cycle counts or estimates |
| 17 | C++ migration | NOT PERFORMED | Preserve C ABI pending explicit scope |
