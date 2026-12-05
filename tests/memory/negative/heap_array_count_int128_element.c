// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/heap_array_fill_read.c
// Pins: 0065 item 1 and item 16 (H1 audit note 6, the refusal at encode.cpp's element-type branch had no test): a counted allocation of `__int128` elements: refused at the call's line (`a counted allocation of this integer type (__int128, _BitInt: M8)`), never approximated
// Pre-registered from audit H1 (build/m4.5e2/s5/auditor-report-H1.md), before any run; probe r1_int128_element.c (exit 2, `cerastes-unsupported_expression` at the call); UNSURE: that C++ mode reaches the same refusal (the probe ran as C)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
{
  __int128 *p = (__int128 *)malloc(n * sizeof(__int128));  // <- here
  free(p);
  return 0;
}
