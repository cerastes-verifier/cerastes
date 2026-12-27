// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 5 (F1a): one ghost per leaf in f__wf: a division by p[0].y, framed and bounded by the clause over both members, in the pre-state and in the post-state (keep fact of a reads_range, per leaf)
// Pre-registered from record 0082 item 5 (F1a), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool pos_at(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || (p[i].x > 0 && p[i].y > 0);
}

int apart(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(pos_at, p, n))
    CERASTES_REQUIRES(100 / p[0].y >= 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 100 / p[0].y >= 0 && r == 1)
{
  (void)p;
  (void)n;
  return 1;
}
