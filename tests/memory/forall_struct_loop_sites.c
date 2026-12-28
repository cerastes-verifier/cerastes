// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 4 (F1b), question 1981: cell places that frame a member read under the binder in a loop invariant and are not the read's own range: a global structure's atom (`global_whole`, `reads(g)`) and an atom behind a loaded pointer (`loaded`, `reads(*s->h)` with `p == s->h`),. `p` has a range (an invariant over `p[e].x` needs one), and it is empty, so that the cell's place is what frames `p[0].x`
// Pre-registered from record 0082 item 4 and question 1981, before any run of this file
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct H {
  struct P *h;
  int z;
};

CERASTES_PURE bool x_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

struct P g;

int global_whole(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g) && p == &g && cerastes_reads_range(p + 1, 0))
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(g) && r > 0)
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_pos, p, 1))
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  return g.x;
}

int loaded(const struct H *s, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(s->h) && cerastes_reads(*s->h) && p == s->h && cerastes_reads_range(p + 1, 0))
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(s->h) && cerastes_reads(*s->h) && r > 0)
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_pos, p, 1))
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  return s->h->x;
}
