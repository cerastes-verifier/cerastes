// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 9 (A2): cerastes_old of a `bool` or integer member of an element, in a quantified loop invariant: a fill of x that keeps y over the whole range (also in the ensures), a fill that keeps the x of the elements it has not reached, a write of a member beside a `bool` member that keeps the flag, and a nested member p[k].t.a kept while p[i].t.b is written
// Pre-registered from record 0082 item 9 (A2), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct I {
  bool used;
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

CERASTES_PURE bool kept_y(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y == cerastes_old(p[k].y);
}

CERASTES_PURE bool x_unchanged_from(int k, const struct P *p, int m, int i)
{
  return !(i <= k && k < m) || p[k].x == cerastes_old(p[k].x);
}

CERASTES_PURE bool kept_used(int k, const struct I *p, int m)
{
  return !(0 <= k && k < m) || p[k].used == cerastes_old(p[k].used);
}

CERASTES_PURE bool kept_a(int k, const struct Out *p, int m)
{
  return !(0 <= k && k < m) || p[k].t.a == cerastes_old(p[k].t.a);
}

void fill_x(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept_y, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}

void clear_x(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_unchanged_from, p, n, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}

void fill_v(struct I *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept_used, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_used, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].v = 0;
    i = i + 1;
  }
}

void fill_b(struct Out *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept_a, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_a, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].t.b = 0;
    i = i + 1;
  }
}
