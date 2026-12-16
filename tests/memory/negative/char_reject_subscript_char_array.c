// expect: rejected cerastes-char_subscripts @ L12
// mode: c23, c++20
// twin: tests/memory/char_array_local.c
// Pins: 0075 item 1: a plain char index of a character array stays rejected (-Wchar-subscripts at -Wall in both compilers: where char is signed a negative value indexes before the array); the existing pins index int arrays (tests/memory/negative/array_reject_char_subscript.c)
// Pre-registered from record 0075 item 1 (Part A), before any run: rejected cerastes-char_subscripts at the marked line
#include <cerastes.h>
#include <stddef.h>
int pick(char c)
    CERASTES_REQUIRES(0 <= c && c < 3)
{
  char a[3] = {1, 2, 3};
  return a[c];  // <- here
}
