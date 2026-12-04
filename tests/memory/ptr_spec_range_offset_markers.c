// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 8 with record 0060 item 12 (the markers follow the bounds): a `must_init` filler over `owns_range(p + 1, 3)` that writes the three elements by straight-line stores (no flags on entry, every element's flag of [1, 4) on return, and none for element 0), its caller passes an array declared without an initializer and reads two elements the filler wrote; a `ref_to_uninit` function over the same range that writes one element (no flags on entry, `old(flag) ==> flag` on return), its caller passes an initialized array and reads an element below the range and one inside it after the call
// Pre-registered from record 0065 item 8 and record 0060 item 12, before any run: verifies. The count is the constant 3 and the stores are straight-line: a loop filler needs a quantified invariant over an offset base (Part C4's, not built here). UNSURE (all fail closed if wrong): (1) the marker rows at an offset (the filler's flags of [offset_of(p) + 1, + 3) and the caller's call rows marking a[1..3]: the lowering's first marker consumer at a non-zero offset); (2) `a[1] + (a[3] - a[3])` as in range_marker_must_init.c (reads of elements the filler promised to initialize but whose values it does not state); (3) `a[0] + (a[3] - a[3])` after the `ref_to_uninit` call: a[0], outside the lent range, keeps its value and flag, a[3] inside it keeps its flag
#include <cerastes.h>

void fill3_at_one(int *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 3))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, 3) && p[1] == 1)
{
  p[1] = 1;
  p[2] = 2;
  p[3] = 3;
}

int use_fill(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_UNINIT int a[4];
  fill3_at_one(a);
  return a[1] + (a[3] - a[3]);
}

void wr_at_one(int *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 3))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, 3))
{
  p[2] = 7;
}

int use_ref(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[4] = {1, 2, 3, 4};
  wr_at_one(a);
  return a[0] + (a[3] - a[3]);
}
