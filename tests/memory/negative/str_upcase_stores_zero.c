// expect: error invariant-preserved @ L24
// mode: c23, c++20
// twin: tests/memory/str_upcase.c
// Pins: 0075 items 3 and 5 (S61 (a) upcase_zero_fail): the loop stores a zero for an 'a' (a zero before the terminator): the invariant "no cell below i is zero" is not preserved
// Pre-registered from record 0075 item 3 and 5 (Part B), before any run: invariant-preserved at the marked line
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
  CERASTES_INVARIANT(i <= cerastes_strlen(s) && cerastes_forall(nonzero_below, s, i) && cerastes_forall(kept_from, s, i, cerastes_strlen(s)))  // <- here
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    if (s[i] == 'a') {
      s[i] = 0;
    }
    i++;
  }
}
