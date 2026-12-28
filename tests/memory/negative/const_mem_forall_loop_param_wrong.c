// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/const_mem_forall_loop_param.c
// Pins: a wrong value of an element behind the loop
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

int lp(struct rec s)
    CERASTES_REQUIRES(s.id == 7 && s.m[0] > 0 && s.m[1] > 0 && s.m[2] > 0 && s.m[3] > 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(pos_at, s.m, 4))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.m[i] = 4;
    i = i + 1;
  }
  CERASTES_CHECK(first(s.m, 4) == 1);  // <- d
  return s.id;
}
