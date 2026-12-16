// expect: error postcondition @ L38
// mode: c23, c++20
// twin: tests/memory/str_owned_calls_strlen.c
// Pins: 0075 items 3 and 6 (a way to change the length): the owned range is lent to a callee that stores a zero at p[0]; the owned atom's no-zero row fails at the closing brace
// Pre-registered from record 0075 item 3 and 6 (Part B), before any run: postcondition at the marked line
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

void zero_first(char *p, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0] == 0)
{
  (void)n;
  p[0] = 0;
}

void lend_zero(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  size_t n = my_strlen(s);
  if (0 < n) {
    zero_first(s, n);
  }
}  // <- here
