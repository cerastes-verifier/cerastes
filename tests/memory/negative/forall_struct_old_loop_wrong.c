// expect: error invariant-preserved @ L33
// expect: error invariant-preserved @ L47
// expect: error invariant-preserved @ L61
// expect: error invariant-preserved @ L75
// expect: error invariant-entry @ L89
// expect: error invariant-preserved @ L112
// mode: c23, c++20
// twin: tests/memory/forall_struct_old_loop.c
// Pins: 0082 item 9 (A2): the entry value is the value at the FUNCTION's entry. `writes_y`, `through_second` and `by_copy` change the member the invariant keeps (by the root, by a second pointer, by a structure copy); `claims_x` keeps x while the loop writes it (a tautology if the entry read were read as the current one); `after_write` writes p[0].y before the loop, so the invariant is false at entry; `two_reads` reads the entry value of y twice in one clause and claims it is 1 where it is 0 (the lint cannot tell one `old` of the two dropped: record 0082 item 11 (6)). Pre-registered from record 0082 item 9 and record 0065 item 14, before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool kept_y(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y == cerastes_old(p[k].y);
}

CERASTES_PURE bool kept_x(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == cerastes_old(p[k].x);
}

void writes_y(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    p[i].y = 0;
    i = i + 1;
  }
}

void through_second(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    struct P *q = &p[i];
    q->y = 0;
    i = i + 1;
  }
}

void by_copy(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    struct P t = {0, 0};
    p[i] = t;
    i = i + 1;
  }
}

void claims_x(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_x, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}

void after_write(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[0].y = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}

CERASTES_PURE bool zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y == 0;
}

CERASTES_PURE bool was_one(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || (p[k].y == 1 && cerastes_old(p[k].y) == 1 && cerastes_old(p[k].y) >= 0);
}

void two_reads(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(zero, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(was_one, p, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].y = 1;
    i = i + 1;
  }
}
