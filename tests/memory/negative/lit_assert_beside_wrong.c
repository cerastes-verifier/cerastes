// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/lit_assert_beside.c
// Pins: the same unit: the literal's length is claimed to be 6 beside the assert
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: postcondition at the marked line
#include <assert.h>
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

size_t hello(void)
    CERASTES_ENSURES(r, r == 6)
{
  assert(1 + 1 == 2);
  return my_strlen("hello");  // <- here
}
