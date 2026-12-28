// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 9 (A2): two elements, or two parameters, in one quantified loop invariant: a shift by one place upwards, from the top, keeps p[k + 1].y equal to the entry value of p[k].y; and the entry value of `q[k].y`, read through a second parameter whose entry values agree with p's, stays what it was while the loop clears q's y
// Pre-registered from record 0082 item 9 (A2): verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool shifted(int k, const struct P *p, int lo, int m)
{
  return !(lo <= k && k < m - 1) || p[k + 1].y == cerastes_old(p[k].y);
}

CERASTES_PURE bool upto(int k, const struct P *p, int i)
{
  return !(0 <= k && k <= i) || p[k].y == cerastes_old(p[k].y);
}

CERASTES_PURE bool agree(int k, const struct P *p, const struct P *q, int m)
{
  return !(0 <= k && k < m) || p[k].y == q[k].y;
}

CERASTES_PURE bool was_q(int k, const struct P *p, const struct P *q, int m)
{
  return !(0 <= k && k < m) || p[k].y == cerastes_old(q[k].y);
}

void shift_up(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 4)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(shifted, p, 0, n))
{
  int i = n - 1;
  CERASTES_INVARIANT(0 <= i && i <= n - 1 && cerastes_forall(upto, p, i) && cerastes_forall(shifted, p, i, n))
  CERASTES_DECREASES(i)
  while (0 < i) {
    p[i].y = p[i - 1].y;
    i = i - 1;
  }
}

void through_other(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n) && 1 <= n && n <= 4 && cerastes_forall(agree, p, q, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n) && cerastes_forall(was_q, p, q, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(was_q, p, q, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    q[i].y = 0;
    p[i].x = 0;
    i = i + 1;
  }
}
