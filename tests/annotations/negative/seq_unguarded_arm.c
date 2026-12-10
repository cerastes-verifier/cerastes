// expect: error out-of-bounds @ L11
// mode: c23, c++20
// twin: tests/annotations/seq_guarded_rows.c
// Pins: 0074 item 5: the row of `_at` in an arm of `?:` whose condition does not mention the length
// Pre-registered from record 0074 (Part A), before any run: out-of-bounds at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int pick_first(int c, cerastes_seq(int) s)
{
  return c ? cerastes_seq_at(s, 0) : 0;  // <- here
}

void use_pick(void)
{
  CERASTES_CHECK(pick_first(0, cerastes_seq_empty(int)) == 0);
}
