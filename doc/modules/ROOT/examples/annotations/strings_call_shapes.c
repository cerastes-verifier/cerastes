// expect: verified
// expect: native-ok
// mode: c23, c++20
// One callee, four shapes of argument: a literal, an array, a pointer local tied to an array, and the caller's own string at an offset.
// Derived from tests/memory/lit_strlen_arg.c, str_call_array.c, str_call_pointer_local.c and str_call_offset.c.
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

size_t from_literal(void)
    CERASTES_ENSURES(r, r == 13)
{
  return my_strlen("Hello, world!");
}

size_t from_array(void)
    CERASTES_ENSURES(r, r == 3)
{
  char buf[4] = "abc";
  return my_strlen(buf);
}

size_t from_array_local(void)
    CERASTES_ENSURES(r, r == 2)
{
  char buf[4] = "abc";
  const char *q = buf + 1;
  return my_strlen(q);
}

size_t from_own_string(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && 1 <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s) - 1)
{
  return my_strlen(s + 1);
}
// end::source[]
