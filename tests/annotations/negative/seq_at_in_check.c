// expect: error out-of-bounds @ L17
// mode: c23, c++20
// twin: tests/annotations/seq_in_check.c
// Pins: 0074 items 3 and 5: the row of `_at` in a `check`, at the check
// Pre-registered from record 0074 (Part A), before any run: out-of-bounds at the check line
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) tbl(void)
{
  return cerastes_seq_of(int, 5, 6, 7);
}

void check_table(void)
{
  CERASTES_CHECK(cerastes_seq_at(tbl(), 3) < INT_MAX);  // <- here
}
