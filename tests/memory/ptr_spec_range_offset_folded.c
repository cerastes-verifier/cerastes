// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 1 and 8 (audit round C-b, finding W1): an offset written as a difference of constants that is POSITIVE, `p + (2 - 1)`, is an offset and verifies (the fix of W1 must refuse `p + (0 - 1)` and not every `(a - b)`: ptr_spec_reject_negative_constants_folded.c); the callee holds [1, 1 + n), the caller lends [1, 4) of a local array and keeps `a[0]`
// Pre-registered from record 0065 item 8 and the auditor's r01 of round C-b (`p + (n - n + 1)` is an offset and `p + (1 - 1)` is refused as another offset against a bare `p`, which this file does not write: both sides spell `p + (2 - 1)`), before any run: verifies. UNSURE: whether the pair `p + (2 - 1)` against `p + (2 - 1)` is a partner (the same text twice: the record's partner rule is structural equality of the count and the same offset), and whether the front end folds `(2 - 1)` to `1` first (then it is `p + 1`, which verifies in ptr_spec_range_offset_get_set.c)
#include <cerastes.h>

void fold_ok(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + (2 - 1), n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p + (2 - 1), n))
{
  (void)n;
  p[1] = 0;
}

int use_fold(void)
    CERASTES_ENSURES(r, r == 7)
{
  int a[4] = {7, 1, 2, 3};
  fold_ok(a, 3);
  return a[0];
}
