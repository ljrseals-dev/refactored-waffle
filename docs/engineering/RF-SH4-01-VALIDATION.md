# RF-SH4-01 Validation

**Status:** Test suite WRITTEN — NOT EXECUTED against real SH-4 target.

## Test matrix

| Case                              | Expected | Notes                          |
|-----------------------------------|----------|--------------------------------|
| Identical normals                 | TRUE     |                                |
| Parallel (scaled)                 | TRUE     |                                |
| Anti-parallel                     | TRUE     | `|cos|`                       |
| Perpendicular                     | FALSE    |                                |
| Orthogonal diagonal               | FALSE    |                                |
| cos = 0.974                       | FALSE    |                                |
| cos = 0.976                       | TRUE     |                                |
| cos == 0.975 exactly              | FALSE    | strict `>`                     |
| nextafter below / above           | FALSE / TRUE | boundary                |
| Unnormalized parallel / anti      | TRUE     |                                |
| Zero-length first / second / both | FALSE    |                                |
| NaN / Inf components              | FALSE    | defined behavior               |
| Tiny / huge valid normals         | ref-eq   | differential                   |
| Randomized 100k vectors           | 0 mismatches | LCG seed 0xC0FFEE         |

## Acceptance criteria

- Zero Boolean mismatches between reference and optimized path on the validated domain.
- Boundary cases use `nextafterf` so they land on the correct side of 0.975F.
- Degenerate and non-finite inputs never produce UB or crash; return FALSE.

## How to run (host)

```sh
make test
# or
cc -std=c99 -Wall -Wextra -DSHZ_VEC3_TEST_HOOKS -Iinclude \
   src/ninja/plane_parallel.c include/math_stubs.c tests/test_parallel.c \
   -lm -o build/test_parallel && ./build/test_parallel
```

## Target notes

On real SH-4 the same sources should be compiled with:

```
-DSH4_TARGET -DSHZ_VEC3_FAST_PARALLEL
```

and linked against the authentic SH4ZAM implementation. Assembly inspection:

```
sh-elf-objdump -d plane_parallel.o | grep -E 'fsrra|fipr|fsqrt|fdiv'
```

must show FSRRA / FIPR on the fast path and absence of FSQRT/FDIV.
