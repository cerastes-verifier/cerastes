// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/const_conv_struct_member_atom.c
// Pins: a member atom over a pointer to `const` asks `write`: a `const` local structure does not give it
#include <cerastes.h>

struct S {
  int x;
  int y;
};

void f(const struct S *p)
    CERASTES_REQUIRES(cerastes_owns(p->x))
    CERASTES_ENSURES(cerastes_owns(p->x) && p->x == 2);

void use(void)
{
  const struct S s = {1, 2};
  f(&s);  // <- here
}
