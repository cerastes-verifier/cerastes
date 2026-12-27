// expect: error permission @ L33
// expect: error permission @ L42
// mode: c23, c++20
// twin: tests/memory/ptr_spec_offset_struct.c
// Pins: 0065 item 8 over structures (record 0064 item 7): the caller owns [0, m) with m >= 3 and lends [1, 4) to `set_first_y` (n = 3 at offset 1): structure 3 is outside what it holds, so the call needs a permission the caller does not hold (off by one in the callee's range at its offset, over structures). The second function is the same for the element atom over structures (`owns(p[i])`, the range over ONE structure): the caller owns [0, n) and lends structure n, one past its range Until M4.5e1f each call drew two permission errors at its line, the shape row and the marked row of the leaf (corrected under question 160, audit round C-c, T1 (b)); each draws one now (record 0081 item 4, order D: the marked rows of an owned range of structures, rows or matrices stand before its shape row). Pre-registered from record 0065 item 8, before any run: one permission at the call; UNSURE then: one error or more at the call
// M4.5e1f flip F6, `use_elem` (L33): the element atom `owns(p[i])` is a range of one slot; its marked row fails first, "(the member `x` of the element)", and ends the path
// M4.5e1f flip F6, `use_range` (L42): the same for the range atom at its offset, "(the member `x` of every element)"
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
