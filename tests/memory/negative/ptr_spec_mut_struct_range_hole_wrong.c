// expect: error uninitialized @ L32
// mode: c23, c++20
// twin: tests/memory/ptr_spec_offset_struct.c
// Pins: record 0067 item 10: closes the S55 survivor groups of an offset range of structures at a call site (ptr_spec_offset_struct_range_short_wrong.c's rows 233 to 236 and 323): the caller (a `ref_to_uninit` parameter over four structures) has written every member but `q[1].x`, so only the flag row of the call's first member for its first element fails (uninitialized at the call); the permission rows hold
// Pre-registered from record 0067 item 10, before any run: one `uninitialized` at the call in both modes. UNSURE: the call's row for the second member may report the same error once more (merged when its text is equal)
#include <cerastes.h>

struct P {
  int x;
  int y;
};

void touch(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(&p[1], n) && 3 <= n)
    CERASTES_ENSURES(cerastes_owns_range(&p[1], n))
{
  (void)p;
  (void)n;
}

void lend_with_a_hole(struct P *q CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns_range(q, 4))
    CERASTES_ENSURES(cerastes_owns_range(q, 4))
{
  q[0].x = 0;
  q[0].y = 0;
  q[1].y = 1;
  q[2].x = 2;
  q[2].y = 2;
  q[3].x = 3;
  q[3].y = 3;
  touch(q, 3);  // <- here
}
