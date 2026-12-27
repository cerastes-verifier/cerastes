// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 3 (F1a): two members of one element under one binder; a guard that reads memory (p[i].x == 0 || p[i].y >= 0), arithmetic over two members, a caller that establishes the clause from a local array and a callee that uses it through one member
// Pre-registered from record 0082 item 3 (F1a), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool ordered_at(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || (0 <= p[i].x && p[i].x <= 100 && p[i].x <= p[i].y && p[i].y <= 100 && p[i].x + p[i].y <= 200);
}

CERASTES_PURE bool used_at(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x == 0 || p[i].y >= 0;
}

int upper(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(ordered_at, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r)
{
  (void)n;
  return p[2].y;
}

int flagged(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(used_at, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r)
{
  (void)n;
  if (p[1].x != 0) {
    return p[1].y;
  }
  return 0;
}

int caller(void)
    CERASTES_ENSURES(r, 0 <= r)
{
  struct P v[3] = {{0, 1}, {1, 2}, {2, 3}};
  int a = upper(v, 3);
  int b = flagged(v, 3);
  if (a < 0) {
    return 0;
  }
  return b;
}
