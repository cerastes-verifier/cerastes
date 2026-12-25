// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: a member atom over a pointer to `const` is not lent a frozen structure
// Pre-registered from record 0078 items 2, 3 and 13 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

void set_x(const struct S *s)
    CERASTES_REQUIRES(cerastes_owns(s->x))
    CERASTES_ENSURES(cerastes_owns(s->x) && s->x == 3)
{
  ((struct S *)s)->x = 3;
}

void f(void)
{
  const struct S s = {1, 2};
  set_x(&s);  // <- here
}
