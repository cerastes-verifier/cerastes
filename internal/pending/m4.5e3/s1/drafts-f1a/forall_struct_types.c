// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 4 (F1a): the clause over one structure type is framed by that type's range only: a write through a range of another structure type of the same layout keeps it
// Pre-registered from record 0082 item 4 (F1a), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct R {
  int x;
  int y;
};

CERASTES_PURE bool px_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

int pick(const struct P *p, struct R *s, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_owns_range(s, n) && 0 < n && cerastes_forall(px_pos, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_owns_range(s, n) && 0 < r && cerastes_forall(px_pos, p, n))
{
  (void)n;
  s[0].x = -1;
  return p[0].x;
}
