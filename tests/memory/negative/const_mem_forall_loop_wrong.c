// expect: error check @ L40
// expect: error check @ L54
// expect: error invariant-preserved @ L62
// mode: c23, c++20
// twin: tests/memory/const_mem_forall_loop.c
// Pins: a `const` member the callee does not keep is unknown behind the loop, `check(false)` fails, and a write of 0 breaks the invariant
// Pre-registered at the join of S15's Part M with M4.5e3's session 4 from Audit J's programs and their run
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int id;
  int m[4];
};

CERASTES_PURE bool pos_at(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] > 0; }
CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

void h(struct rec *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_forall(pos_at, p->m, 4))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_forall(pos_at, p->m, 4))
{
  p->m[1] = 9;
}

int lo(void)
{
  struct rec s = {7, {1, 2, 3, 4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(pos_at, s.m, 4))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    h(&s);
    i = i + 1;
  }
  CERASTES_CHECK(s.id == 7);  // <- a
  return 0;
}

int lo2(void)
{
  struct rec s = {7, {1, 2, 3, 4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(pos_at, s.m, 4))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    h(&s);
    i = i + 1;
  }
  CERASTES_CHECK(false);  // <- b
  return 0;
}

int lo3(void)
{
  struct rec s = {7, {1, 2, 3, 4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(pos_at, s.m, 4))  // <- c
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.m[i] = i;
    i = i + 1;
  }
  return s.id;
}
