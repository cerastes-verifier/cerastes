// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3 (S15, question 1522); was `negative/str_reject_owns_atom_const.c`: a callee may ask `owns_string` over a pointer to `const`
#include <cerastes.h>
#include <stddef.h>

size_t f(const char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
{
  (void)s;
  return 0;
}
