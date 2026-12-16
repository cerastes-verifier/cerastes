// expect: error check @ L14
// mode: c23, c++20
// twin: tests/memory/str_term_positions.c
// Pins: 0075 item 4 (ghost code): the ghost local is strlen(s) + 1, the check says it equals strlen(s)
// Pre-registered from record 0075 item 4 (Part B), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t ghost_wrong(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
  CERASTES_GHOST(size_t g = cerastes_strlen(s) + 1);
  CERASTES_CHECK(g == cerastes_strlen(s));  // <- here
  (void)s;
  return 0;
}
