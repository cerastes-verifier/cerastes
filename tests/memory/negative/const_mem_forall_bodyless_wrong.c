// expect: error check @ L25
// expect: error check @ L33
// mode: c23, c++20
// twin: tests/memory/const_mem_forall_bodyless.c
// Pins: behind such a contract `check(false)` fails, and an element the contract says nothing more of is unknown
// Pre-registered at the join of S15's Part M with M4.5e3's session 4 from Audit J's programs and their run
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int id;
  int m[4];
};

CERASTES_PURE bool pos_at(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] > 0; }

void n(struct rec *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == cerastes_old(p->id) && cerastes_forall(pos_at, p->m, 4));

int loc(void)
{
  struct rec s = {7, {-1, 2, 3, 4}};
  n(&s);
  CERASTES_CHECK(false);  // <- a
  return 0;
}

int loc2(void)
{
  struct rec s = {7, {-1, 2, 3, 4}};
  n(&s);
  CERASTES_CHECK(s.m[1] == 2);  // <- b
  return 0;
}
