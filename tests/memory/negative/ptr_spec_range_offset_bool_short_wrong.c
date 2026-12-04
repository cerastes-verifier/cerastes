// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_bool.c
// Pins: 0065 item 2 and 8 (audit round C-b, note F5): the same callee; the caller passes `true` with a THREE-element local array, so the range [1, 4) ends one element past the array: the call needs a permission the caller does not hold (a bool offset that were read as 0 would verify it)
// Pre-registered from record 0065 items 2 and 8 and the auditor's r51 of round C-b, before any run: one permission at the call, as ptr_spec_range_offset_caller_short_wrong.c ("calls `set1`, which needs to own `q[3]`"). UNSURE: the category (an `out-of-bounds` row of the call's bound may come first, as there) and one error or more at the call
#include <cerastes.h>

int touch(int *p, bool b, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + b, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p + b, n))
{
  (void)n;
  if (b) {
    p[1] = 7;
  } else {
    p[0] = 7;
  }
  return 0;
}

int use_true_short(void)
{
  int a[3] = {5, 0, 0};
  touch(a, true, 3);  // <- here
  return a[0];
}
