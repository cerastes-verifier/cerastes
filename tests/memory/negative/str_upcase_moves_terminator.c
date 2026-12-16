// expect: error postcondition @ L33
// mode: c23, c++20
// twin: tests/memory/str_upcase.c
// Pins: 0075 item 3 (S61 (a) upcase_term_fail): after the loop (i == strlen(s)) the terminator cell is overwritten: the ensures's restated s[strlen(s)] == 0 fails at the closing brace
// Pre-registered from record 0075 item 3 (Part B), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonzero_below(size_t k, const char *s, size_t n)
{
  return !(k < n) || s[k] != 0;
}

CERASTES_PURE bool kept_from(size_t k, const char *s, size_t i, size_t n)
{
  return !(i <= k && k <= n) || s[k] == cerastes_old(s[k]);
}

void upcase(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s) && cerastes_forall(nonzero_below, s, i) && cerastes_forall(kept_from, s, i, cerastes_strlen(s)))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    if ('a' <= s[i] && s[i] <= 'z') {
      s[i] = s[i] - 32;
    }
    i++;
  }
  s[i] = 'x';
}  // <- here
