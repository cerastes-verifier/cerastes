// expect: error check @ L38
// mode: c23, c++20
// twin: tests/memory/lit_string_param_chain.c
// Pins: the length of "hello" + 2 after two calls is claimed to be 5
// Pre-registered from record 0075 items 6 (i) and (ii), 8 and 9 (Part C1), before any run: check at the marked line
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

size_t inner(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  return my_strlen(s);
}

size_t outer(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  return inner(s);
}

int main(void)
{
  size_t m = outer(&"hello"[2]);
  CERASTES_CHECK(m == 5);  // <- here
  (void)m;
  return 0;
}
