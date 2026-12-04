// expect: error uninitialized @ L21
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_markers.c
// Pins: 0065 item 8 with record 0060 item 12: the caller passes an array without an initializer to the `must_init` filler over `owns_range(p + 1, 3)` and then reads `a[0]`, the element BELOW the offset range: the filler promised [1, 4) and never touched element 0, so the read is uninitialized (if the call's marker rows lost the offset they would mark [0, 3) and this read would verify)
// Pre-registered from record 0065 item 8 and record 0060 item 12, before any run: one uninitialized at the read. UNSURE: nothing in the record beyond the first run of the markers at an offset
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
{
  CERASTES_UNINIT int a[4];
  fill3_at_one(a);
  return a[0];  // <- here
}
