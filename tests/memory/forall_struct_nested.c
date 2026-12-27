// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 2 (F1a): a member step through a nested structure (v[i].t.x): a callee proves the clause, another uses it through the same member, a caller passes a local array through both; a negative index constant (v[i - 1].t.x); a cell atom on the nested member (`reads(v->t)`) frames the leaf below it, `v[i].t.x`, at its one slot
// Pre-registered from record 0082 item 2 (F1a), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct T {
  int x;
  int y;
};

struct V {
  struct T t;
  int k;
};

CERASTES_PURE bool inner_pos(int i, const struct V *v, int n)
{
  return !(0 <= i && i < n) || v[i].t.x > 0;
}

void set_pos(struct V *v, int n)
    CERASTES_REQUIRES(cerastes_owns_range(v, n) && n == 2)
    CERASTES_ENSURES(cerastes_owns_range(v, n) && cerastes_forall(inner_pos, v, n))
{
  (void)n;
  v[0].t.x = 1;
  v[1].t.x = 2;
}

int second(const struct V *v, int n)
    CERASTES_REQUIRES(cerastes_reads_range(v, n) && n == 2 && cerastes_forall(inner_pos, v, n))
    CERASTES_ENSURES(r, cerastes_reads_range(v, n) && 0 < r)
{
  (void)n;
  return v[1].t.x;
}

int caller(void)
    CERASTES_ENSURES(r, 0 < r)
{
  struct V w[2] = {{{0, 0}, 0}, {{0, 0}, 0}};
  set_pos(w, 2);
  return second(w, 2);
}

CERASTES_PURE bool inner_up(int i, const struct V *v, int n)
{
  return !(1 <= i && i < n) || v[i - 1].t.x <= v[i].t.x;
}

int rising(const struct V *v, int n)
    CERASTES_REQUIRES(cerastes_reads_range(v, n) && n == 2 && cerastes_forall(inner_up, v, n))
    CERASTES_ENSURES(r, cerastes_reads_range(v, n) && r == 1)
{
  (void)n;
  return v[0].t.x <= v[1].t.x;
}

int caller_rising(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct V w[2] = {{{1, 0}, 0}, {{2, 0}, 0}};
  return rising(w, 2);
}

void keep_inner(const struct V *v)
    CERASTES_REQUIRES(cerastes_reads(v->t) && cerastes_forall(inner_pos, v, 1))
    CERASTES_ENSURES(cerastes_reads(v->t) && cerastes_forall(inner_pos, v, 1))
{
  (void)v;
}
