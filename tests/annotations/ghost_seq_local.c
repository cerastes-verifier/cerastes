// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 13 (b), 15 and 2: a sequence ghost local built with `_of` and `_concat`, assigned once, and named in three `check`s (length, an element, the whole sequence)
// Pre-registered from record 0074 (Part G), before any run: verifies in both modes (twin: negative/ghost_seq_check_wrong.c)
#include <cerastes.h>
#include <stddef.h>

void build(void)
{
  CERASTES_GHOST(cerastes_seq(int) s = cerastes_seq_of(int, 1, 2));
  CERASTES_GHOST(s = cerastes_seq_concat(s, cerastes_seq_of(int, 3)));
  CERASTES_CHECK(cerastes_seq_len(s) == 3);
  CERASTES_CHECK(cerastes_seq_at(s, 2) == 3);
  CERASTES_CHECK(s == cerastes_seq_of(int, 1, 2, 3));
}
