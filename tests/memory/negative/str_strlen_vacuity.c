// expect: error check @ L13
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3 (vacuity of the read atom): a function whose requires is cerastes_string(s) has CERASTES_CHECK(false) in its body; the atom is satisfiable, so the check fails
// Pre-registered from record 0075 item 3 (Part B), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t vac(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
  CERASTES_CHECK(false);  // <- here
  (void)s;
  return 0;
}
