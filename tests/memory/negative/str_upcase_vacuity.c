// expect: error check @ L13
// mode: c23, c++20
// twin: tests/memory/str_upcase.c
// Pins: 0075 item 3 (vacuity of the owned atom): a function whose requires is cerastes_owns_string(s) has CERASTES_CHECK(false)
// Pre-registered from record 0075 item 3 (Part B), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>

void vac_owned(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  CERASTES_CHECK(false);  // <- here
  (void)s;
}
