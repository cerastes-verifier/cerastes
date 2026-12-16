// expect: error out-of-bounds @ L15
// mode: c23
// c-only: char s[3] = "abc" (no room for the terminator) is C; C++ refuses it (error #144)
// twin: tests/memory/char_strinit_local.c
// Pins: 0075 item 2: in C, char s[3] = "abc" has the three bytes and no terminator (no compiler warns below -Wextra, record 0020 item 5's union rule does not refuse it): the read at the index 3, where a terminator would be, is past the array. No must-verify positive can exist (gcc and clang warn at -Wextra, the native-ok flags); the twin names the exact-fit positive, which has the same storage
// Pre-registered from record 0075 item 2 (Part A), before any run: out-of-bounds at the marked line
#include <cerastes.h>
#include <stddef.h>
int tail(int i)
    CERASTES_REQUIRES(0 <= i && i <= 3)
    CERASTES_ENSURES(r, r == 0)
{
  char s[3] = "abc";
  CERASTES_CHECK(s[0] == 97 && s[1] == 98 && s[2] == 99);
  int v = s[i];  // <- here
  return v - v;
}
