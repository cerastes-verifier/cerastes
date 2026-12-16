// expect: error check @ L12
// mode: c23, c++20
// twin: tests/memory/char_strinit_local.c
// Pins: 0075 item 2: the second byte of "abc" is 'b' (98), not 'x'
// Pre-registered from record 0075 item 2 (Part A), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int init_c(void)
    CERASTES_ENSURES(r, r == 0)
{
  char s[] = "abc";
  CERASTES_CHECK(s[1] == 'x');  // <- here
  return s[3];
}
