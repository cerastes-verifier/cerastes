// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 9 (audit round C-a, finding 10: the element atom at a constant zero is accepted as a plain range of one through the Builder's zero drop; it needs its tests): a setter and a getter whose atom is `owns(p[0])` (the same spelling in the requires and the ensures: they partner), and a caller that owns a whole range of n >= 1 and lends element 0; the elements after it keep the caller's permission
// CORRECTED after the second end-to-end probe (edg-backend report 8; question 160): `use_first` failed `postcondition` at its `return get_first(q);` for a reason that is the PROGRAM's own: `get_first` owns `p[0]`, so it may write it, and its ensures `r == p[0]` names the new value without saying it is unchanged, so after the call q[0] is unconstrained and `r == 7` does not follow (the same program written with `owns_range(p, 1)` fails identically on the base, edg-backend report 6 finding 3 and this instance's single-file runs). `get_first` now ensures `p[0] == cerastes_old(p[0])`; the `owns_range(p, 1)` spelling of the corrected program verifies on the local lane (e2-edg50).
// Pre-registered from audit round C-a (finding 10), before any run: verifies. UNSURE: whether `owns(p[0])` is the plain range of one in every consumer (the call rows, the framing of `use_first`'s own range)
#include <cerastes.h>

void set_first(int *p, int v)
    CERASTES_REQUIRES(cerastes_owns(p[0]))
    CERASTES_ENSURES(cerastes_owns(p[0]) && p[0] == v)
{
  p[0] = v;
}

int get_first(int *p)
    CERASTES_REQUIRES(cerastes_owns(p[0]))
    CERASTES_ENSURES(r, cerastes_owns(p[0]) && r == p[0] && p[0] == cerastes_old(p[0]))
{
  return p[0];
}

int use_first(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(q, n) && r == 7)
{
  (void)n;
  set_first(q, 7);
  return get_first(q);
}
