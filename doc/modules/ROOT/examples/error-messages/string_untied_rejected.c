// expect: rejected cerastes-string @ L30
// mode: c23, c++20
// A pointer local that is assigned in a branch is not tied to one buffer, so cerastes cannot name the buffer of the string.
// Derived from tests/memory/negative/str_reject_arg_untied_local.c.
// tag::source[]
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

size_t f(int c)
{
  char a[4] = "abc";
  char b[4] = "xyz";
  const char *q = a;
  if (c != 0) {
    q = b;
  }
  return my_strlen(q);
}
// end::source[]
