// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: `owns_block` over a pointer to `const` is not lent a frozen local: it has no token
// Pre-registered from record 0078 items 2, 3 and 13 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void dispose(const int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
{
  free((void *)p);
}

void f(void)
{
  const int k = 1;
  dispose(&k);  // <- here
}
