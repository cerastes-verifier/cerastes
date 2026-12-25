// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/const_conv_owns_range_param.c
// Pins: `owns_range` over a pointer to `const` asks `write`: a `const` local array does not give it
#include <cerastes.h>
#include <stddef.h>
void clear(const int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)p;
  (void)n;
}

void use(void)
{
  const int a[2] = {1, 2};
  clear(a, 2);  // <- here
}
