// expect: verified
// expect: native-ok
// mode: c23, c++20
// A string literal is read-only storage with known bytes: read at a constant index through a pointer local and at a variable index under a bound.
// Derived from tests/memory/lit_ptr_local_init.c and lit_subscript_var.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

int second(void)
    CERASTES_ENSURES(r, r == 98)
{
  const char *p = "abc";
  return p[1];
}

int terminator(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *p = "abc";
  return p[3];
}

int h(size_t i)
    CERASTES_REQUIRES(i < 13)
    CERASTES_ENSURES(r, r > 0)
{
  return "Hello, world!"[i];
}

int at(int i)
    CERASTES_REQUIRES(0 <= i && i < 4)
    CERASTES_ENSURES(r, r == 97 || r == 98 || r == 99 || r == 0)
{
  return "abc"[i];
}
// end::source[]
