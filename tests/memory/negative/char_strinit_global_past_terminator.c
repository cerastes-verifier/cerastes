// expect: error out-of-bounds @ L13
// mode: c23, c++20
// twin: tests/memory/char_strinit_global.c
// Pins: 0063 item 3 and 0075 item 2: a global char c_fit[4] = "abc" has four elements, the read at the variable index 4 is past the array
// Pre-registered from record 0075 item 2 (Part A), before any run: out-of-bounds at the marked line
#include <cerastes.h>
#include <stddef.h>
static char c_fit[4] = "abc";

int main(void)
{
  int i = 4;
  int v = c_fit[i];  // <- here
  return v - v;
}
