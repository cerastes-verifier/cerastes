// expect: error uninitialized @ L12
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_markers.c
// Pins: 0065 item 8 with record 0060 item 12 (S44 (h) ref_read_first at an offset): the `ref_to_uninit` function over `owns_range(p + 1, 3)` reads p[1] before writing it, and its marker says nothing of [1, 4) is initialized on entry: uninitialized at the read
// Pre-registered from record 0065 item 8 and record 0060 item 12, before any run: one uninitialized at the read of p[1]. UNSURE: nothing in the record beyond the first run of the markers at an offset (the caller is the positive's and is fine)
#include <cerastes.h>

void wr_at_one(int *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 3))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, 3))
{
  int x = p[1];  // <- here
  p[1] = x;
}

int use_ref(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[4] = {1, 2, 3, 4};
  wr_at_one(a);
  return a[0] + (a[3] - a[3]);
}
