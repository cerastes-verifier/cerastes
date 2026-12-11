// expect: error invariant-preserved @ L17
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/ghost_loop_prefix.c
// Pins: 0074 item 15: the ghost assignment appends `0` instead of `a[i]`: the invariant's element conjunct is not preserved (one error at the invariant's line)
// Pre-registered from record 0074 (Part G), before any run: one error, `invariant-preserved` at the invariant line, in both modes; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int copy_prefix(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == n)
{
  (void)a;
  int i = 0;
  CERASTES_GHOST(cerastes_seq(int) pre = cerastes_seq_empty(int));
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_seq_len(pre) == i && (i == 0 || cerastes_seq_at(pre, i - 1) == a[i - 1]))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_GHOST(pre = cerastes_seq_concat(pre, cerastes_seq_of(int, 0)));
    i = i + 1;
  }
  CERASTES_CHECK(cerastes_seq_len(pre) == n);
  return i;
}
