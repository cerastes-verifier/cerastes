// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/const_conv_owns_element.c
// Pins: the element atom over a `const` pointee asks `write`, which a `const` array does not give
// Pre-registered from record 0078 and Audit C (S1, N5), before these files were first run
#include <cerastes.h>
#include <stddef.h>

void set1(const int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(p[1]))
    CERASTES_ENSURES(cerastes_owns(p[1]) && p[1] == 7)
{
  (void)n;
  ((int *)p)[1] = 7;
}

int f(void)
{
  const int a[3] = {1, 2, 3};
  set1(a, 3);  // <- here
  return a[1];
}
