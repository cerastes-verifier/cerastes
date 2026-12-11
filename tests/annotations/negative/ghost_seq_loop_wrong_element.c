// expect: error invariant-preserved @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_seq_in_loop.c
// Pins: 0074 items 15 and 5: the invariant claims the last element is `i` (it is `i - 1`): holds at entry (guarded by `i == 0 ||`), not preserved
// Pre-registered from record 0074 (Part G), before any run: one error, `invariant-preserved` at the invariant line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

void fill_seq(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
{
  int i = 0;
  CERASTES_GHOST(cerastes_seq(int) s = cerastes_seq_empty(int));
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_seq_len(s) == i && (i == 0 || cerastes_seq_at(s, i - 1) == i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_GHOST(s = cerastes_seq_concat(s, cerastes_seq_of(int, i)));
    i = i + 1;
  }
  CERASTES_CHECK(cerastes_seq_len(s) == n);
}
