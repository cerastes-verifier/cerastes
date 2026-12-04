// expect: error out-of-bounds @ L15
// expect: error permission @ L15
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_loop.c
// Pins: 0065 item 8 with record 0060 item 11 (S44 (g) toofar, N1, as range_loop_fill_high.c): the fill loop runs to `i <= n`: `p[k + n]` is one past the range [k, k + n) and nothing says the block is longer: its bound row and its write-permission row fail at the store (two real cases at one line; the failed permission row's assumption ends the path, so nothing is reported for the invariant)
// Pre-registered from record 0065 item 8 and record 0060 item 11, before any run: out-of-bounds and permission at the store, in that order. UNSURE: whether the bound row fails at the offset (the block's length is known only to cover [offset_of(p), offset_of(p) + k + n) by the shape line, so p[k + n] is not known to be in bounds: the same reason as the zero form), else one permission alone
#include <cerastes.h>

void fill_high(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 1000 && 0 <= n && n <= 1000)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i <= n) {
    p[k + i] = i;  // <- here
    i++;
  }
}
