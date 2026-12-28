// expect: error invariant-preserved @ L34
// expect: error invariant-preserved @ L47
// expect: error invariant-preserved @ L61
// expect: error invariant-preserved @ L74
// mode: c23, c++20
// twin: tests/memory/forall_struct_loop_fill.c
// Pins: 0082 items 4 and 5 (F1b): an invariant that reads the member x over the whole range does not survive a write to it, whichever way the body makes it: through the root (p[i].x), through a second pointer to the slot (q->x), by a callee that states the new value, and by a copy of a whole structure over the element
// Pre-registered from record 0082 item 4 (F1b), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_nonneg(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x >= 0;
}

void set_x(struct P *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q) && q->x == -1)
{
  q->x = -1;
}

void by_root(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(x_nonneg, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_nonneg, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = -1;
    i = i + 1;
  }
}

void by_second_pointer(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(x_nonneg, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_nonneg, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    struct P *q = &p[i];
    q->x = -1;
    i = i + 1;
  }
}

void by_call(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(x_nonneg, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_nonneg, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    set_x(&p[i]);
    i = i + 1;
  }
}

void by_copy(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(x_nonneg, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_nonneg, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    struct P t = {-1, 0};
    p[i] = t;
    i = i + 1;
  }
}
