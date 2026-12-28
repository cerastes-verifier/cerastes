// expect: rejected cerastes-unsupported_annotation @ L47
// expect: rejected cerastes-unsupported_annotation @ L60
// expect: rejected cerastes-unsupported_annotation @ L73
// expect: rejected cerastes-unsupported_annotation @ L86
// mode: c23, c++20
// twin: tests/memory/forall_struct_old_loop.c
// Pins: 0082 items 2 and 9 (A2): shapes of cerastes_old in a quantified loop invariant that stay refused (M8): a pointer member, another index than the quantified variable (p[k + 1].y, p[0].y) and the unindexed p->y
// Pre-registered from record 0082 item 9 and record 0065 item 14, before the code: rejected
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct L {
  struct L *next;
  int v;
};

CERASTES_PURE bool kept_next(int k, const struct L *p, int m)
{
  return !(0 <= k && k < m) || p[k].next == cerastes_old(p[k].next);
}

CERASTES_PURE bool kept_after(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m - 1) || p[k].x == 0 || p[k + 1].y == cerastes_old(p[k + 1].y);
}

CERASTES_PURE bool kept_first(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0 || p[0].y == cerastes_old(p[0].y);
}

CERASTES_PURE bool kept_head(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0 || p->y == cerastes_old(p->y);
}

void pointer_member(struct L *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_next, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].v = 0;
    i = i + 1;
  }
}

void offset_index(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_after, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}

void constant_index(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_first, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}

void arrow_read(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_head, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}
