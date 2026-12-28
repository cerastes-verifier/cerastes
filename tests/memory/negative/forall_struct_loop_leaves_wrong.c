// expect: error invariant-preserved @ L65
// expect: error invariant-preserved @ L79
// expect: error invariant-preserved @ L92
// expect: error invariant-preserved @ L105
// expect: error uninitialized @ L121
// mode: c23, c++20
// twin: tests/memory/forall_struct_loop_leaves.c
// Pins: 0082 item 2 (F1b): `retire_used` marks the element used and stores -1 (the guarded clause is not preserved); `renumber` writes the member v itself in decreasing order (p[k].v <= p[k + 1].v is lost); `set_a` writes the nested member the invariant reads; `fill_global` stores 1 where the invariant says 0; and `used_unwritten` leaves `.v` unwritten in a used element, under the guarded clause (uninitialized: the positive's `sparse_invariant` leaves it unwritten in an unused one); each one error at its invariant
// Pre-registered from record 0061 item 9 and record 0082 item 4 (F1b), before the code; `used_unwritten` was added later, after a run of its shape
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

void retire_used(struct I *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(used_nonneg, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(used_nonneg, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].used = true;
    p[i].v = -1;
    i = i + 1;
  }
}

void renumber(struct S *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && n <= 100 && cerastes_forall(sorted_v, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(sorted_v, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].v = 100 - i;
    i = i + 1;
  }
}

void set_a(struct Out *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(a_nonneg, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(a_nonneg, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].t.a = -1;
    i = i + 1;
  }
}

void fill_global(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(x_is_zero, g, i))  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    g[i].x = 1;
    i = i + 1;
  }
}

int used_unwritten(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct I v[2];
  v[0].used = true;
  v[0].v = 1;
  v[1].used = true;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(used_nonneg, v, 2))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  return v[0].v - v[0].v;
}
