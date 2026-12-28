// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 items 2 and 4 (F1b): a quantified invariant over two members with a guard that reads one of them (!p[k].used || p[k].v >= 0); two classes of one root (p[k].v <= p[k + 1].v) kept while the loop writes the other member; a nested member p[k].t.a kept while p[i].t.b is written; a global array of structures: an invariant over g, then the same fact in a check after the loop; and `sparse_invariant`: in a loop invariant the guard over `.used` narrows the rows of `.v`, so an element that is not used needs no value in `.v` (a `check` asks for it: negative/forall_struct_check_guard_false_alarm.c)
// Pre-registered from record 0082 items 2 and 4 (F1b), before the code: verifies; `sparse_invariant` was added later, after a run of its shape
#include <cerastes.h>
#include <stddef.h>

struct I {
  bool used;
  int v;
};

struct S {
  int key;
  int v;
};

struct In {
  int a;
  int b;
};

struct Out {
  struct In t;
  int z;
};

struct P {
  int x;
  int y;
};

CERASTES_PURE bool used_nonneg(int k, const struct I *p, int m)
{
  return !(0 <= k && k < m) || !p[k].used || p[k].v >= 0;
}

CERASTES_PURE bool sorted_v(int k, const struct S *p, int m)
{
  return !(0 <= k && k < m - 1) || p[k].v <= p[k + 1].v;
}

CERASTES_PURE bool a_nonneg(int k, const struct Out *p, int m)
{
  return !(0 <= k && k < m) || p[k].t.a >= 0;
}

CERASTES_PURE bool x_is_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0;
}

struct P g[3];

void retire(struct I *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(used_nonneg, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(used_nonneg, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(used_nonneg, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].used = false;
    p[i].v = -1;
    i = i + 1;
  }
}

void rekey(struct S *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(sorted_v, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(sorted_v, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(sorted_v, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].key = 0;
    i = i + 1;
  }
}

void set_b(struct Out *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(a_nonneg, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(a_nonneg, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(a_nonneg, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].t.b = -1;
    i = i + 1;
  }
}

void fill_global(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(x_is_zero, g, i))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    g[i].x = 0;
    i = i + 1;
  }
  CERASTES_CHECK(cerastes_forall(x_is_zero, g, 3));
  CERASTES_CHECK(g[2].x == 0);
}

int sparse_invariant(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct I v[2];
  v[0].used = true;
  v[0].v = 1;
  v[1].used = false;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(used_nonneg, v, 2))
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  return v[0].v - v[0].v;
}
