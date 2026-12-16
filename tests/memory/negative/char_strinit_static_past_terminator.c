// expect: error out-of-bounds @ L12
// mode: c23, c++20
// twin: tests/memory/char_strinit_static_local.c
// Pins: 0063 items 7 and 9 and 0075 item 2: a static local unsigned char s[] = "abc" has four elements, the read at the variable index 4 is past the array
// Pre-registered from record 0075 item 2 (Part A), before any run: out-of-bounds at the marked line
#include <cerastes.h>
#include <stddef.h>
int main(void)
{
  static unsigned char s[] = "abc";
  int i = 4;
  int v = s[i];  // <- here
  return v - v;
}
