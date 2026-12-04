// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_folded.c
// Pins: 0065 items 1 and 8 (audit round C-b, finding W1's positive twin): `p + (2 - 1)` is the offset 1, and the caller passes a THREE-element local array, so the range [1, 4) ends one element past it: the call needs a permission the caller does not hold (a fold that read `(2 - 1)` as 0, or dropped it, would verify)
// Pre-registered from record 0065 item 8, before any run: one permission at the call, as ptr_spec_range_offset_caller_short_wrong.c. UNSURE: the category (an `out-of-bounds` row of the call's bound may come first, as there) and one error or more at the call
#include <cerastes.h>

void fold_ok(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + (2 - 1), n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p + (2 - 1), n))
{
  (void)n;
  p[1] = 0;
}

int use_fold_short(void)
{
  int a[3] = {7, 1, 2};
  fold_ok(a, 3);  // <- here
  return a[0];
}
