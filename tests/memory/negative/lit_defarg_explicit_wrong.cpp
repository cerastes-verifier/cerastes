// expect: error postcondition @ L32
// mode: c++20
// twin: tests/memory/lit_defarg_explicit.cpp
// Pins: the same unit with the sum claimed to be 9 (it is 8): a written literal beside a literal default is read as itself
// Pre-registered from record 0075 item 10 (g) (Part C1), before any run: postcondition at the marked line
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

size_t dlen(const char *s = "dflt", int k = 3)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  (void)k;
  return my_strlen(s);
}

size_t both(void)
    CERASTES_ENSURES(r, r == 9)
{
  return dlen("abc") + dlen("hello", 7);  // <- here
}
