// expect: error check @ L52
// mode: c23, c++20
// twin: tests/memory/str_upcase_caller.c
// Pins: 0075 items 3, 5 and 6 (iii) (vacuity of the owned atom's restated rows at a call, S61 (a) upcase_caller_vacuity_fail): after upcase(buf) of "abc" the rows the caller learns are consistent, so CERASTES_CHECK(false) fails
// Pre-registered from record 0075 item 6 (Part B), before any run: check at the marked line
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
{
  char buf[4] = "abc";
  upcase(buf);
  size_t n = my_strlen(buf);
  CERASTES_CHECK(false);  // <- here
  return n;
}
