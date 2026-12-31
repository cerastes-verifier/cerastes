// expect: error precondition @ L30
// mode: c23, c++20
// twin: tests/memory/forall_strlen_argument_or.c
// Pins: record 0086 item 8, question 2243 (c): the quantifier over the length of the string is false for one of its characters, and the other side of the `||` does not hold
#include <cerastes.h>
#include <stddef.h>
#include <string.h>
CERASTES_PURE bool no_a(size_t k, const char *s, size_t n)
{
  return !(k < n) || s[k] != 'a';
}

void walk(const char *s, int c)
    CERASTES_REQUIRES(cerastes_string(s) && (c > 0 || cerastes_forall(no_a, s, cerastes_strlen(s))))
    CERASTES_ENSURES(cerastes_string(s))
{
  size_t len = strlen(s); int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_DECREASES(2 - k)
  CERASTES_INVARIANT(c > 0 || cerastes_forall(no_a, s, len))
  while (k < 2) {
    k = k + 1;
  }
  (void)s; (void)len;
  (void)c;
}

void caller(void)
{
  walk("ba", 0);
}
