// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/const_conv_owns_range_offset.c
// Pins: the offset range over a `const` pointee asks `write`, which a `const` array does not give
// Pre-registered from record 0078 and Audit C (S1, N5), before these files were first run
#include <cerastes.h>
#include <stddef.h>

void setr(const int *p, int n)
    CERASTES_REQUIRES(n > 0 && n < 100 && cerastes_owns_range(p + 1, n))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n))
{
  (void)n;
  ((int *)p)[1] = 7;
}

int f(void)
{
  const int a[4] = {1, 2, 3, 4};
  setr(a, 3);  // <- here
  return a[0];
}
