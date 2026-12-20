// expect: error out-of-bounds @ L25
// mode: c23, c++20
// The array holds no zero, so it is not a string: the call fails.
// Derived from tests/memory/negative/str_call_array_no_terminator.c.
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

int main(void)
{
  char buf[3] = {'a', 'b', 'c'};
  size_t n = my_strlen(buf);
  (void)n;
  return 0;
}
// end::source[]
