# SH4ZAM API Audit

Status: WRITTEN — declarations assumed from screenshot of Sega SA2 source.

## Expected API surface
| Symbol                               | Assumed signature                  |
|--------------------------------------|------------------------------------|
| shz_vec3_t                           | struct { Float x,y,z,w; } (4-lane) |
| shz_vec3_deref(const Float*)         | shz_vec3_t                         |
| shz_vec3_dot(shz_vec3_t, shz_vec3_t) | Float                              |
| shz_vec3_magnitude_inv_fsrra(shz_vec3_t) | Float                          |

## Unverified on target
- Whether shz_vec3_dot maps to FIPR.
- Whether shz_vec3_magnitude_inv_fsrra maps to FSRRA.
- Struct alignment / calling convention.
- Whether 4th lane (w) is zeroed by deref.

## Host shim
include/sg_xpt.h under -DSH4ZAM_HOST_SHIM provides exact 1/sqrt for host
differential testing only. Does NOT verify FSRRA accuracy.
