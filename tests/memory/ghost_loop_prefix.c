// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 15, 5 and 3 (the ported loops' shape): a prefix sequence kept by a loop over a range parameter, `pre = pre ++ [a[i]]` each iteration, named in the invariant with its length and its last element (`i == 0 || at(pre, i - 1) == a[i - 1]`: the element read is framed by the loop's range); the `check` after the loop uses the length
// Pre-registered from record 0074 (Part G), before any run: verifies in both modes (twins: negative/ghost_prefix_wrong_element.c, ghost_prefix_no_append.c, ghost_prefix_drop_conjunct.c)
#include <cerastes.h>
#include <stddef.h>

int copy_prefix(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == n)
{
  (void)a;
  int i = 0;
  CERASTES_GHOST(cerastes_seq(int) pre = cerastes_seq_empty(int));
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_seq_len(pre) == i && (i == 0 || cerastes_seq_at(pre, i - 1) == a[i - 1]))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_GHOST(pre = cerastes_seq_concat(pre, cerastes_seq_of(int, a[i])));
    i = i + 1;
  }
  CERASTES_CHECK(cerastes_seq_len(pre) == n);
  return i;
}
