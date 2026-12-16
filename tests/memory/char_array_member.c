// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0063 items 6 and 8 over the three character types (item 1): a structure with a character array member of each type, a nested braced initializer, a member read and written through a pointer under owns(*b), the values known after the call
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
struct B {
  char c[3];
  signed char s[3];
  unsigned char u[3];
};

void set_b(struct B *b)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b) && b->c[1] == 7 && b->s[1] == -7 && b->u[1] == 200)
{
  b->c[1] = 7;
  b->s[1] = -7;
  b->u[1] = 200;
}

int local_b(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct B b = {{1, 2, 3}, {-1, -2, -3}, {250, 251, 252}};
  CERASTES_CHECK(b.c[2] == 3 && b.s[0] == -1 && b.u[2] == 252);
  set_b(&b);
  CERASTES_CHECK(b.c[1] == 7 && b.s[1] == -7 && b.u[1] == 200);
  return b.c[1] + b.s[1] + b.u[1] - 200;
}
