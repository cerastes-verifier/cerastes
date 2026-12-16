// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 3 and 5 (question 583): upcase in place under the owned atom: owns_string in requires and ensures (the ensures restates both value rows for the same length), a loop that writes non-zero characters with the user's two invariants (no cell below i is zero; every cell from i to strlen(s) keeps its entry value, through cerastes_old under the binder) and the measure strlen(s) - i (S61 (a) upcase)
// Pre-registered from record 0075 item 3 and 5 (Part B), before any run: verifies in both modes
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
}
