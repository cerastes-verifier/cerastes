// expect: error check @ L12
// mode: c23, c++20
// twin: tests/memory/char_strinit_local.c
// Pins: 0075 item 2: the elements of unsigned char u[6] = "abc" after the terminator are zero, so u[4] is 0, not 97
// Pre-registered from record 0075 item 2 (Part A), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int init_u(void)
    CERASTES_ENSURES(r, r == 0)
{
  unsigned char u[6] = "abc";
  CERASTES_CHECK(u[4] == 'a');  // <- here
  return u[5];
}
