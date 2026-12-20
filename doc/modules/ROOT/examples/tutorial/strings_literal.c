// expect: verified
// expect: native-ok
// mode: c23, c++20
// A string literal is a string of known length, and a pointer local initialized from one can be read.
// Derived from tests/memory/lit_strlen_arg.c and tests/memory/lit_ptr_local_init.c.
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

size_t hello(void)
    CERASTES_ENSURES(r, r == 13)
{
  return my_strlen("Hello, world!");
}

int second(void)
    CERASTES_ENSURES(r, r == 98)
{
  const char *p = "abc";
  return p[1];
}

int main(void)
{
  size_t n = hello();
  CERASTES_CHECK(n == 13);
  (void)n;
  return second() - 98;
}
// end::source[]
