// expect: verified
// expect: native-ok
// mode: c23, c++20
// A ghost local keeps the elements the loop has passed: the invariant names it, and the program never sees it.
// Derived from tests/memory/ghost_loop_prefix.c.
// tag::source[]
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
// end::source[]
