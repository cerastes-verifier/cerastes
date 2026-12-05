// expect: rejected cerastes-unsupported_type @ L14
// expect: rejected cerastes-unsupported_expression @ L15
// mode: c23, c++20
// twin: tests/memory/heap_array_fill_read.c
// Pins: 0065 item 16 (the one accepted spelling is `(T *)malloc(n * sizeof(T))`): `void *m = malloc(n * sizeof(int))`: the `void *` local is refused where it is declared (`unsupported_type` at the malloc's line, the result is not converted to `T *` directly) and `free(m)` of a `void *` is refused at its own line (`unsupported_expression`); two refusals, both fail closed (corrected at the first run: the expectation had the one at the malloc's line)
// Pre-registered from record 0065 item 16, before any run; first-run correction (edg-backend-3's rejection run): two refusals, the declaration's `unsupported_type` and the `free`'s `unsupported_expression`
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  void *m = malloc(n * sizeof(int));  // <- here
  free(m);  // <- here
  return 0;
}
