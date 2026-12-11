// expect: error check @ L23
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/ghost_loop_prefix.c
// Pins: 0074 item 15 (a ghost assignment in a loop is a write of that loop): the invariant leaves out the prefix's length and elements, so the loop's havoc of `pre` leaves nothing known and the `check` after the loop fails
// Pre-registered from record 0074 (Part G), before any run: one error, `check` at the `check` line after the loop, in both modes; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int copy_prefix(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == n)
{
  (void)a;
  int i = 0;
  CERASTES_GHOST(cerastes_seq(int) pre = cerastes_seq_empty(int));
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_GHOST(pre = cerastes_seq_concat(pre, cerastes_seq_of(int, a[i])));
    i = i + 1;
  }
  CERASTES_CHECK(cerastes_seq_len(pre) == n);  // <- here
  return i;
}
