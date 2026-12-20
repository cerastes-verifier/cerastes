// expect: verified
// expect: native-ok
// mode: c23, c++20
// A string function: strlen in index form over a string atom, and a caller that passes an array holding a string.
// Derived from tests/memory/str_strlen_index.c and tests/memory/str_call_array.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

// tag::strlen[]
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
// end::strlen[]

// tag::caller[]
int main(void)
{
  char buf[] = "hello";
  size_t n = my_strlen(buf);
  CERASTES_CHECK(n == 5);
  (void)n;
  return 0;
}
// end::caller[]
// end::source[]
