// expect: error permission @ L33
// expect: error permission @ L33
// expect: error permission @ L42
// expect: error permission @ L42
// mode: c23, c++20
// twin: tests/memory/ptr_spec_offset_struct.c
// Pins: 0065 item 8 over structures (record 0064 item 7): the caller owns [0, m) with m >= 3 and lends [1, 4) to `set_first_y` (n = 3 at offset 1): structure 3 is outside what it holds, so the call needs a permission the caller does not hold (off by one in the callee's range at its offset, over structures). The second function is the same for the element atom over structures (`owns(p[i])`, the range over ONE structure): the caller owns [0, n) and lends structure n, one past its range Corrected under question 160 after the lane run (audit round C-c, T1 (b)): each call draws TWO permission errors at its line, the shape row ("calls `set_y`, which needs to own `q[n]`") and the marked row of the leaf, the same with "(the member `x` of the element)" / "of every element", both for the one reason this twin is about, as tests/memory/negative/range_struct_forward_one_more.c has them (the same pair at one line, zero offset); the header registers both. Pre-registered from record 0065 item 8, before any run: one permission at the call; UNSURE then: one error or more at the call
#include <cerastes.h>
struct P {
  int x;
  int y;
};

void set_first_y(struct P *p, int n, int v)
    CERASTES_REQUIRES(cerastes_owns_range(&p[1], n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(&p[1], n) && p[1].y == v)
{
  (void)n;
  p[1].y = v;
}

void set_y(struct P *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(cerastes_owns(p[i]) && p[i].y == v)
{
  p[i].y = v;
}

int use_elem(struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 2 <= n)
    CERASTES_ENSURES(cerastes_owns_range(q, n))
{
  set_y(q, n, 9);  // <- here
  return 0;
}

int use_range(struct P *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && 3 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(q, m))
{
  (void)m;
  set_first_y(q, 3, 9);  // <- here
  return 0;
}
