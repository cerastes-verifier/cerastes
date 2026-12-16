// expect: error check @ L12
// mode: c23, c++20
// twin: tests/memory/char_strinit_braced.c
// Pins: Audit A's should-fix 3: the third byte of {"abc"} is 'c' (99), not 'x'
// Pre-registered from record 0075 item 2 (Part A), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int braced_c(void)
    CERASTES_ENSURES(r, r == 0)
{
  char s[] = {"abc"};
  CERASTES_CHECK(s[2] == 'x');  // <- here
  return s[3];
}
