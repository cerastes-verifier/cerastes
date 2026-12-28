// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the mutable array of an object that has a `const` member as the argument of a quantifier and of a pure function (record 0082 item 6 beside record 0078 item 10): a local in a `check` and in a loop invariant, a by-value parameter in a `check`, `p->m` in a contract, a global structure's `gs.m`, and a nested structure's `gb.r.m`
// Pre-registered at the join of S15's Part M with M4.5e3's session 4, before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int id;
  int m[4];
};

struct box {
  struct rec r;
  int n;
};

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

struct rec gs = {7, {1, 2, 3, 4}};
struct box gb = {{7, {1, 2, 3, 4}}, 0};

int of_local(void)
{
  struct rec s = {7, {1, 2, 3, 4}};
  CERASTES_CHECK(cerastes_forall(pos_at, s.m, 4));
  s.m[0] = 5;
  CERASTES_CHECK(cerastes_forall(pos_at, s.m, 4));
  CERASTES_CHECK(first(s.m, 4) == 5);
  return s.id;
}

int of_loop(void)
{
  struct rec s = {7, {1, 2, 3, 4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(pos_at, s.m, 4) && s.id == 7)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.m[i] = 9;
    i = i + 1;
  }
  CERASTES_CHECK(cerastes_forall(pos_at, s.m, 4));
  return s.id;
}

int of_param(struct rec s)
    CERASTES_REQUIRES(s.m[0] > 0 && s.m[1] > 0 && s.m[2] > 0 && s.m[3] > 0)
{
  CERASTES_CHECK(cerastes_forall(pos_at, s.m, 4));
  return s.id;
}

int of_pointer(struct rec *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_forall(pos_at, p->m, 4))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_forall(pos_at, p->m, 4) && p->id == cerastes_old(p->id))
{
  p->m[1] = 3;
  return p->id;
}

int of_global(void)
    CERASTES_REQUIRES(cerastes_owns(gs) && cerastes_forall(pos_at, gs.m, 4))
    CERASTES_ENSURES(cerastes_owns(gs) && cerastes_forall(pos_at, gs.m, 4) && gs.id == cerastes_old(gs.id))
{
  gs.m[1] = 3;
  return gs.id;
}

int of_nested(void)
    CERASTES_REQUIRES(cerastes_owns(gb) && cerastes_forall(pos_at, gb.r.m, 4))
    CERASTES_ENSURES(cerastes_owns(gb) && gb.r.id == cerastes_old(gb.r.id))
{
  struct box b = {{7, {1, 2, 3, 4}}, 0};
  CERASTES_CHECK(cerastes_forall(pos_at, b.r.m, 4));
  CERASTES_CHECK(cerastes_forall(pos_at, gb.r.m, 4));
  return b.r.id;
}
