// expect: verified
// expect: native-ok
// mode: c23, c++20
// Each call names its buffer: the fix of string_untied_rejected.c.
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
  if (c != 0) {
    return my_strlen(b);
  }
  return my_strlen(a);
}
// end::source[]
