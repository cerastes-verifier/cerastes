// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/ptr_spec_struct_range_offset_shape.c
// Pins: 0065 item 8, the conjunct `0 <= k` of the shape row of an owned range of structures at an offset (record 0081 item 4, order D: its marked rows stand before the shape row): `k = -1` through `&p[2]` names the cells `p[1..3)`, which the caller holds, so the marked rows and the liveness row hold and only the shape row fails: one `permission` at the call
// Pre-registered from record 0065 item 8, before its first run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

void at(struct P *p, int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(&p[k], n))
    CERASTES_ENSURES(cerastes_owns_range(&p[k], n))
{
  (void)p;
  (void)n;
  (void)k;
}

void at_before(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 5 < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  at(&p[2], 2, -1); // <- here
}
