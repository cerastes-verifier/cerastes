// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2 and 8 (audit round C-b, note F5: KEPT AS BUILT, "a `bool` operand follows the subscript's rule"): the offset of a range atom is a `bool` parameter, `owns_range(p + b, n)`, which is 0 or 1; the callee writes `p[1]` when `b` holds and `p[0]` otherwise (each inside its own range), a caller that passes `true` lends [1, 4) of a four-element local array and keeps `a[0]`, a caller that passes `false` lends [0, 3) of a three-element one; the twin ptr_spec_range_offset_bool_short_wrong.c passes `true` with an array one element short
// Pre-registered from record 0065 item 2 (a bool operand follows the subscript's rule) and the auditor's r49 and r51 of round C-b (`owns_range(p + true, n)` and `owns_range(p + b, n)` with a `bool` parameter verify in both modes with offset 1 or 0; `p + false` is `p`: r07), before any run in this tree. The record's wording leaves one thing open (report F5: whether the rule WANTS a bool offset refused): this file expects it accepted, as built, and the first run on a build that refuses it must be reported, not corrected. UNSURE: the conditional write `if (b) { p[1] = 7; } else { p[0] = 7; }` against a symbolic offset that the lowering reads as a bool converted to an integer (the audit probed bodies that write `p[1]` after `p + true` and `(void)p` after `p + b`, not a branch on b); the two callers' constant arguments `true` and `false`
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

int use_true(void)
    CERASTES_ENSURES(r, r == 5)
{
  int a[4] = {5, 0, 0, 0};
  touch(a, true, 3);
  return a[0];
}

int use_false(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[3] = {1, 2, 3};
  touch(c, false, 3);
  return 0;
}
