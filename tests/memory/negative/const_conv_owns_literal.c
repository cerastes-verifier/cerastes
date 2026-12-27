// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: `owns_string` over a pointer to `const` is not lent a literal
// Pre-registered from record 0078 items 2, 3 and 13, before any run
#include <cerastes.h>
#include <stddef.h>

void upper_first(const char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s) && 0 < cerastes_strlen(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  ((char *)s)[0] = 'X';
}

void f(void)
{
  upper_first("abc");  // <- here
}
