// expect: error invariant-entry @ L37
// expect: error invariant-preserved @ L50
// expect: error uninitialized @ L63
// expect: error invariant-preserved @ L63
// mode: c23, c++20
// twin: tests/memory/forall_struct_loop_fill.c
// Pins: 0082 item 4 (F1b): `y_entry` asks the invariant about a member nothing established (invariant-entry alone: the loop writes x only, so it keeps it); `x_value` stores 1 (invariant-preserved alone); `x_skip` writes the other member and never x: the flag row of x (uninitialized) and the user's clause (invariant-preserved), both at the invariant (question 254, per leaf)
// Pre-registered from record 0061 item 9 and record 0082 item 4 (F1b), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_is_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0;
}

CERASTES_PURE bool y_nonneg(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y >= 0;
}

CERASTES_PURE bool x_is_index(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == k;
}

void y_entry(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(y_nonneg, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}

void x_value(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_is_zero, p, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 1;
    i = i + 1;
  }
}

int x_skip(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P v[3];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(x_is_index, v, i))  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].y = i;
    i = i + 1;
  }
  return v[0].x;
}
