// expect: error postcondition @ L17
// mode: c23, c++20
// twin: tests/memory/lit_recursion.c
// Pins: the recursion over "aba" claims r == 0 for every i (the count of 'a' from index 0 is 2)
// Pre-registered from record 0075 item 9 (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int count_a(int i)
    CERASTES_REQUIRES(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    CERASTES_ENSURES(r, r == 0)
{
  if (i == 3) {
    return 0;
  }
  int here = "aba"[i] == 'a' ? 1 : 0;
  return here + count_a(i + 1);  // <- here
}
