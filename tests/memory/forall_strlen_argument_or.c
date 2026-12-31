// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 8: `cerastes_strlen(s)` as an argument of a quantifier on the left of `||` (a contract) and on its right (a loop invariant) is the length on
// entry; it names no comparison of `s`
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool no_a(size_t k, const char *s, size_t n)
{
  return !(k < n) || s[k] != 'a';
}

void walk(const char *s, int c)
    CERASTES_REQUIRES(cerastes_string(s) && (cerastes_forall(no_a, s, cerastes_strlen(s)) || c > 0))
    CERASTES_ENSURES(cerastes_string(s))
{
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_DECREASES(2 - k)
  CERASTES_INVARIANT(c > 0 || cerastes_forall(no_a, s, cerastes_strlen(s)))
  while (k < 2) {
    k = k + 1;
  }
  (void)s;
  (void)c;
}

void caller(void)
{
  walk("bb", 0);
}
