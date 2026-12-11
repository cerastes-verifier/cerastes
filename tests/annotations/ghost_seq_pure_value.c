// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 13 (b), 15 and 5: ghost locals initialized from a `pure` function's value and from `_take` and `_drop` of another ghost local (their rows hold at the statements' lines), named in a `check`
// Pre-registered from record 0074 (Part G), before any run: verifies in both modes (twins: negative/ghost_init_take_past.c, ghost_init_at_end.c, ghost_init_drop_negative.c, ghost_assign_take_past.c, ghost_init_callee_requires.c)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) tbl(void)
{
  return cerastes_seq_of(int, 5, 6, 7);
}

void keep_table(void)
{
  CERASTES_GHOST(cerastes_seq(int) t = tbl());
  CERASTES_GHOST(cerastes_seq(int) head = cerastes_seq_take(t, 2));
  CERASTES_GHOST(cerastes_seq(int) tail = cerastes_seq_drop(t, 2));
  CERASTES_CHECK(cerastes_seq_concat(head, tail) == t);
  CERASTES_CHECK(cerastes_seq_len(tail) == 1 && cerastes_seq_at(tail, 0) == 7);
}
