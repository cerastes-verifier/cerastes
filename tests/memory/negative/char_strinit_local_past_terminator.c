// expect: error out-of-bounds @ L13
// mode: c23, c++20
// twin: tests/memory/char_strinit_local.c
// Pins: 0075 item 2: char s[] = "abc" has four elements (the terminator is the last), so the read at the index 4 is past the array
// Pre-registered from record 0075 item 2 (Part A), before any run: out-of-bounds at the marked line
#include <cerastes.h>
#include <stddef.h>
int at(int i)
    CERASTES_REQUIRES(0 <= i && i <= 4)
    CERASTES_ENSURES(r, r == 0)
{
  char s[] = "abc";
  int v = s[i];  // <- here
  return v - v;
}
