// expect: verified
// expect: native-ok
// mode: c23, c++20
// A function that writes the characters of a string it owns: upcase, and a caller that still knows the length after it.
// Derived from tests/memory/str_upcase.c and tests/memory/str_upcase_caller.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

// tag::upcase[]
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
// end::upcase[]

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
// end::source[]
