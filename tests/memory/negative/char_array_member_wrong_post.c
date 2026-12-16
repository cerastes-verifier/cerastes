// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/memory/char_array_member.c
// Pins: 0063 item 6: the unsigned char member element is stored as 200, the ensures says 201
// Pre-registered from record 0075 item 1 (Part A), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
struct B {
  char c[3];
  signed char s[3];
  unsigned char u[3];
};

void set_b(struct B *b)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b) && b->c[1] == 7 && b->s[1] == -7 && b->u[1] == 201)
{
  b->c[1] = 7;
  b->s[1] = -7;
  b->u[1] = 200;
}  // <- here
