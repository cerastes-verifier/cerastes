// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 8 (S52 (a)): a range at the constant offset 1, `owns_range(p + 1, n)`, with a getter and a setter (the element reads of the ensures are framed by the atom, the accesses pass the bound and permission rows, the range comes back at the same offset) and a caller that owns `owns_range(q, m)` and lends the sub-range [1, 3) to both callees (the derived base is bound to a `Ref` local first, as today)
// Session 3 adds `deref` and `bump` (record 0065 item 7's amendment: `*(p + 1)` and `cerastes_old(*(p + 1))` in a contract are the element read p[1], item 3, with record 0060 item 5's element path, never "a pointer read from an element"). Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: verifies. UNSURE: nothing in the record (it is the S52 (a) program, which verified in the spike); gate-dependent: until Part C is joined the encoder says "no lowering yet"
// CORRECTED by this instance's desk reading after the second end-to-end probe (question 160; the same program fault as ptr_spec_elem_atom_zero.c): `get1` owns the range at `p + 1`, so it may write p[1], and `r == p[1]` alone names the NEW value; `caller` claims `r == 7` after `get1(q, 2)`, which does not follow. `get1` now ensures `p[1] == cerastes_old(p[1])`. Not run (the file waits on C3's callers).
#include <cerastes.h>

int get1(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && r == p[1] && p[1] == cerastes_old(p[1]))
{
  (void)n;
  return p[1];
}

void set1(int *p, int n, int v)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n) && p[1] == v)
{
  (void)n;
  p[1] = v;
}

int deref(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == *(p + 1))
{
  (void)n;
  return p[1];
}

void bump(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && -100 < p[1] && p[1] < 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[1] == cerastes_old(*(p + 1)) + 1)
{
  (void)n;
  p[1] = p[1] + 1;
}

int caller(int *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && 3 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(q, m) && r == 7)
{
  (void)m;
  set1(q, 2, 7);
  return get1(q, 2);
}
