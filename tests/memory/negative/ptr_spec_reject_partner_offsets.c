// expect: rejected cerastes-unsupported_annotation @ L14
// expect: rejected cerastes-unsupported_annotation @ L22
// expect: rejected cerastes-unsupported_annotation @ L30
// expect: rejected cerastes-unsupported_annotation @ L39
// expect: rejected cerastes-unsupported_annotation @ L47
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: 0065 items 8 and 9 (the plan's trap 5 of Part C: UNSOUND IF MISSED): a pair whose offsets differ is refused, never matched: Silicon is no backstop (a contract with its ensures at the requires' offset verifies): `p` against `p + 1`, `p + 1` against `p`, `p + k` against `p + n`; the ensures atom is rejected with "another count or offset"
// Pre-registered from record 0065 items 8 to 10 (Part C), before any run: rejected at each marked line (edg-backend report 5 probes r08, r10, r12b (gate open); rows at each ensures atom for pair1 to pair3). Session 3 adds the two functions of the advisor's settled answer: `owns(p[0])` in the requires against `owns_range(p, 1)` in the ensures, and the reverse, are REJECTED (the settled answer: with a text of its own; the draft ptr_spec_reject_elem_atom_zero_vs_range.c is merged here) while `owns(p[i])` against `owns(p[i])` is a pair and verifies (ptr_spec_elem_atom_get_set.c). UNSURE on the last two rows: the tag (the same refusal as the pairs above is expected) and the line of the ensures clause
#include <cerastes.h>

int pair1(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n))  // <- here
{
  (void)p;
  return n;
}

int pair2(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))  // <- here
{
  (void)p;
  return n;
}

int pair3(int *p, int k, int n)
    CERASTES_REQUIRES(0 <= k && cerastes_owns_range(p + k, n))
    CERASTES_ENSURES(cerastes_owns_range(p + n, n))  // <- here
{
  (void)p;
  (void)k;
  return n;
}

int elem_vs_range(int *p, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns(p[0]))
    CERASTES_ENSURES(cerastes_owns_range(p, 1))  // <- here
{
  (void)p;
  return n;
}

int range_vs_elem(int *p, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns_range(p, 1))
    CERASTES_ENSURES(cerastes_owns(p[0]))  // <- here
{
  (void)p;
  return n;
}
