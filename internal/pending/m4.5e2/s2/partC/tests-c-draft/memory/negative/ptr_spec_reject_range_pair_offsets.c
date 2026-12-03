// expect: rejected cerastes-unsupported_annotation @ L12
// expect: rejected cerastes-unsupported_annotation @ L20
// expect: rejected cerastes-unsupported_annotation @ L28
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: 0065 item 8 (the plan's trap 5 of Part C: UNSOUND IF MISSED): a pair whose offsets differ is refused, never matched: Silicon is no backstop (a contract with its ensures at the requires' offset verifies): `p` against `p + 1`, `p + 1` against `p`, `p + k` against `p + n`; the ensures atom is rejected with "another count or offset"
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes r08, r10, r12b (gate open); rows at each ensures atom)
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
