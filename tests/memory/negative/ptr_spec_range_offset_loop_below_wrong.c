// expect: error permission @ L14
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_loop.c
// Pins: 0065 item 8 (the loop's range place at the offset): the fill loop writes `p[k + i - 1]`: at i == 0 that is `p[k - 1]`, just BELOW the range [k, k + n) that the loop holds; with `1 <= k` stated the lower bound row holds (room below, item 8's note on a read just outside an offset range), so the permission row alone fails: ONE permission at the store (a mutation that drops the offset from the place's LOWER bound only would make the place [0, k + n), which covers every `p[k + i - 1]`, and this test would verify; the positive's `fill_from` catches both bounds losing the offset)
// Pre-registered from record 0065 item 8 and record 0060 item 11, before any run: one permission at the store. UNSURE: one error or more at L14 (an `out-of-bounds` row may join it if the bound row does not see the room that `1 <= k` gives); the message wording ("writes `p[...]`, which this loop does not hold" or the function-level text)
#include <cerastes.h>

void fill_below(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 1 <= k && k <= 1000 && 0 <= n && n <= 1000)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) {
    p[k + i - 1] = i;  // <- here
    i++;
  }
}
