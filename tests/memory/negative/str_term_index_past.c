// expect: error out-of-bounds @ L14
// expect: error permission @ L14
// mode: c23, c++20
// twin: tests/memory/str_term_index.c
// Pins: 0075 item 4 (an element index): s[cerastes_strlen(s) + 1] is past the atom's range (s, strlen(s) + 1) (both rows of the range rule at the line, as N04)
// Pre-registered from record 0075 item 4 (Part B), before any run: out-of-bounds and permission at the marked line
#include <cerastes.h>
#include <stddef.h>

int past(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
  CERASTES_CHECK(s[cerastes_strlen(s) + 1] == 0);  // <- here
  return 0;
}
