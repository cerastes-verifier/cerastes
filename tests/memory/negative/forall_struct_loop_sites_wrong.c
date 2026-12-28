// expect: error permission @ L47
// expect: error permission @ L61
// expect: error permission @ L75
// expect: error invariant-entry @ L90
// expect: error invariant-entry @ L105
// mode: c23, c++20
// twin: tests/memory/forall_struct_loop_sites.c
// Pins: 0082 item 4 (F1b) twin, one fault a function. The first three hold no cell that covers the slot of `p[0].x`: `other_global` points `p` at a second global, `other_member` reads `g.y` only, `other_loaded` points `p` at a second loaded pointer, another one (`s->h != s->o`), whose object is not held. The last two hold the cell and claim more than the clause in the `requires` says (`x > 1` where it says `x > 0`), so the two positives are not vacuous
// Pre-registered from record 0082 item 4 and question 1981, before any run of this file
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct H {
  struct P *h;
  struct P *o;
};

CERASTES_PURE bool x_nonneg(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x >= 0;
}

CERASTES_PURE bool x_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

CERASTES_PURE bool x_gt_one(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 1;
}

struct P g;
struct P g2;

int other_global(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g) && p == &g2 && cerastes_reads_range(p + 1, 0))
    CERASTES_ENSURES(r, cerastes_reads(g) && r == 0)
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_nonneg, p, 1))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  return 0;
}

int other_member(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g.y) && p == &g && cerastes_reads_range(p + 1, 0))
    CERASTES_ENSURES(r, cerastes_reads(g.y) && r == 0)
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_nonneg, p, 1))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  return 0;
}

int other_loaded(const struct H *s, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(s->h) && cerastes_reads(*s->h) && cerastes_reads(s->o) && s->h != s->o && p == s->o && cerastes_reads_range(p + 1, 0))
    CERASTES_ENSURES(r, cerastes_reads(s->h) && cerastes_reads(*s->h) && cerastes_reads(s->o) && r == 0)
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_nonneg, p, 1))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  return 0;
}

int global_over(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g) && p == &g && cerastes_reads_range(p + 1, 0))
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(g) && r == 0)
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_gt_one, p, 1))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  return 0;
}

int loaded_over(const struct H *s, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(s->h) && cerastes_reads(*s->h) && p == s->h && cerastes_reads_range(p + 1, 0))
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(s->h) && cerastes_reads(*s->h) && r == 0)
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_gt_one, p, 1))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  return 0;
}
