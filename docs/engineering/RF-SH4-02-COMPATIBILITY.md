# RF-SH4-02 Compatibility

## Feature-gate matrix
| Macro combo | Behavior |
|-------------|----------|
| (none) | SH4ZAM matched path |
| NONMATCHING | Original scalar path |
| SHZ_VEC3_FAST_PARALLEL + SH4_TARGET | Fast path |
| + SHZ_VEC3_TEST_HOOKS | Fast + test exports |
| + SH4ZAM_HOST_SHIM | Fast path on host (exact 1/sqrt) |

Public signature unchanged. Matched builds preserve original behavior.
