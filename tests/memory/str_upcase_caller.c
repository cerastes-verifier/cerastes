// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 3, 5 and 6 (iii): a caller of the owned atom: after upcase(buf) of char buf[4] = "abc" it knows buf[3] == 0 and strlen == 3 from the restated rows alone (the ghost recomputed on the new heap); S61 (a) upcase_caller
// Pre-registered from record 0075 item 3, 5 and 6 (iii) (Part B), before any run: verifies in both modes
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

size_t after(void)
    CERASTES_ENSURES(r, r == 3)
{
  char buf[4] = "abc";
  upcase(buf);
  CERASTES_CHECK(buf[3] == 0);
  size_t n = my_strlen(buf);
  CERASTES_CHECK(n == 3);
  return n;
}
