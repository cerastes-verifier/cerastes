// expect: error permission @ L14
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_loop.c
// Pins: record 0067 item 10: closes the S55 survivor group "bound-widened of the bounds row of `p[k + i]`" (ptr_spec_range_offset_loop_high_wrong.c's row 88): the loop starts at i == -1, so its first store `p[k + -1]` is one element BELOW the range `[k, k + n)` it holds: the room is stated by `1 <= k`, the bounds row holds for every store (the last one is the range's last element) and ONLY the write-permission row of the first store fails (permission); a bounds row that fails one element early would add an `out-of-bounds` error at the last store
// Pre-registered from record 0067 item 10, before any run: one `permission` at the store in both modes. UNSURE: the bounds row at an arbitrary iteration may not be provable (only the invariant's i <= n and the range atom bound it): then the first run shows an `out-of-bounds` at the same line and the twin is dropped
#include <cerastes.h>

void fill_from_below(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 1 <= k && k <= 1000 && 0 <= n && n <= 1000)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n))
{
  int i = -1;
  CERASTES_INVARIANT(-1 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) {
    p[k + i] = i;  // <- here
    i++;
  }
}
