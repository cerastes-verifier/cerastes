// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/lit_recursion_own_literal.c
// Pins: the same recursion with a wrong result claimed (4 where the literal's length is 3)
// Pre-registered from record 0075 item 9 (Part C1), before any run: postcondition at the marked line (the base case's return; the recursive return follows from the contract)
#include <cerastes.h>
#include <stddef.h>
size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

size_t depth(size_t n)
    CERASTES_DECREASES(n)
    CERASTES_ENSURES(r, r == 4)
{
  if (n == 0) {
    return my_strlen("abc");  // <- here
  }
  return depth(n - 1);
}
