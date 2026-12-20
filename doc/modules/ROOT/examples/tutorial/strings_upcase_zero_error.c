// expect: error invariant-preserved @ L24
// mode: c23, c++20
// The writer stores a zero before the terminator: the string it gives back is shorter, so the invariant is not preserved.
// Derived from tests/memory/negative/str_upcase_stores_zero.c.
// tag::source[]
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
    if (s[i] == 'a') {
      s[i] = 0;
    }
    i++;
  }
}
// end::source[]
