// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/const_conv_str_owns_atom.c
// Pins: `owns_string` over a pointer to `const` asks `write`: a `const` local string does not give it
#include <cerastes.h>
#include <stddef.h>

size_t f(const char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(r, cerastes_owns_string(s))
{
  (void)s;
  return 0;
}

size_t use(void)
{
  const char w[] = "ab";
  return f(w);  // <- here
}
