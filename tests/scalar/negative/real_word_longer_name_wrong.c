// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/scalar/real_word_longer_name.c
// Pins: record 0084 C6, question 2034: the same with a claim that is false
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n < 100)
    CERASTES_ENSURES(r, r == n + 1)
{
  int my__real__ = n < 100 ? n : 0;
  return my__real__;  // <- here
}
