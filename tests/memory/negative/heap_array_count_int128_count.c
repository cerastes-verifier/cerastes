// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/heap_array_fill_read.c
// Pins: 0065 item 1 and item 16 (H1 audit note 6, the refusal `cannot read in one type` had no test): a count converted to `__int128` before the product, `(__int128)n * sizeof(int)`: the product cannot be read in one type, refused at the call's line, never approximated
// Pre-registered from audit H1 (build/m4.5e2/s5/auditor-report-H1.md), before any run; probe a4_int128.c (exit 2, `cerastes-unsupported_expression` at the call); UNSURE: that C++ mode reaches the same refusal (the probe ran as C)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(long n)
    CERASTES_REQUIRES(1 <= n)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *p = (int *)malloc((__int128)n * sizeof(int));  // <- here
  if (p == NULL) {
    return -1;
  }
  p[0] = 7;
  free(p);
  return 0;
}
