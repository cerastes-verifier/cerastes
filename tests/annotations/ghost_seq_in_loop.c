// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 15 and 5: a sequence ghost local kept by a loop with no memory (`s = s ++ [i]`), named in the invariant with its length and its last element (guarded by `i == 0 ||`: the row of `_at`)
// Pre-registered from record 0074 (Part G), before any run: verifies in both modes (twin: negative/ghost_seq_loop_wrong_element.c)
#include <cerastes.h>
#include <stddef.h>

void fill_seq(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
{
  int i = 0;
  CERASTES_GHOST(cerastes_seq(int) s = cerastes_seq_empty(int));
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_seq_len(s) == i && (i == 0 || cerastes_seq_at(s, i - 1) == i - 1))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_GHOST(s = cerastes_seq_concat(s, cerastes_seq_of(int, i)));
    i = i + 1;
  }
  CERASTES_CHECK(cerastes_seq_len(s) == n);
}
