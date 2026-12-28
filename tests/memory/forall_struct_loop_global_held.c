// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 4 (F1b): a quantified invariant over the members of a global array of structures that the function holds by `reads(g)`: every read under the binder is framed, also where a guard reads one member before the fact reads another
// Pre-registered from record 0082 item 4 (F1b) and the Audit B should-fix 1, before this file ran: verifies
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

CERASTES_PURE bool x_small(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x <= 2147483647;
}

CERASTES_PURE bool used_small(int k, const struct I *p, int m)
{
  return !(0 <= k && k < m) || !p[k].used || p[k].v <= 2147483647;
}

struct P ga[2];
struct I gu[2];

int fact(void)
    CERASTES_REQUIRES(cerastes_reads(ga))
    CERASTES_ENSURES(r, cerastes_reads(ga) && r == 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_small, ga, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  return 0;
}

int guarded(void)
    CERASTES_REQUIRES(cerastes_reads(gu))
    CERASTES_ENSURES(r, cerastes_reads(gu) && r == 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(used_small, gu, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  return 0;
}

int main(void)
{
  return fact() + guarded();
}
