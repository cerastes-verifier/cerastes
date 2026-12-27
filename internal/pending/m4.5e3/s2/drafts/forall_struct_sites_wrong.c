// expect: error permission @ L35
// expect: error permission @ L43
// expect: error permission @ L51
// expect: error permission @ L59
// expect: error postcondition @ L71
// expect: error postcondition @ L80
// expect: error postcondition @ L89
// expect: error postcondition @ L98
// expect: error permission @ L103
// expect: error permission @ L109
// mode: c23, c++20
// twin: tests/memory/forall_struct_sites.c
// Pins: 0082 item 4 (F1a) twin, one fault a function. The first four hold no atom that covers the slot of `p[0].x`: `other_global` (L35) points `p` at a second global, `other_member` (L43) reads `g.y` only, `other_loaded` (L51) points `p` at a second loaded pointer whose object is not held, `other_formal` (L59) points `p` at a formal of which nothing is held. The next four hold the atom and claim more than the clause says (`r > 1` where it says `p[0].x > 0`), so the four positives are not vacuous: `global_whole_over` (L71), `global_member_over` (L80), `loaded_over` (L89), `cell_of_other_over` (L98). `guard_other_element` (L103) and `guard_other_load` (L109): the atom that covers `q` stands under a guard that reads `p[0].y`, or `s->h->y` through a loaded pointer, and the contract knows of another element's, or another pointer's, `y` only (carry the lint's limit of record 0082 item 11: a guard's read taken for another read in the framing row would verify them)
// Registered before its first run from record 0082 item 4 (F1a), after the audit of the lowering found these sites without a test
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

CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }

struct P g;
struct P g2;

int other_global(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g) && p == &g2)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1)) // <- here
    CERASTES_ENSURES(r, cerastes_reads(g) && r == 0)
{
  return 0;
}

int other_member(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g.y) && p == &g)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1)) // <- here
    CERASTES_ENSURES(r, cerastes_reads(g.y) && r == 0)
{
  return 0;
}

int other_loaded(const struct H *s, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(s->h) && cerastes_reads(*s->h) && cerastes_reads(s->o) && p == s->o)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1)) // <- here
    CERASTES_ENSURES(r, cerastes_reads(s->h) && cerastes_reads(*s->h) && cerastes_reads(s->o) && r == 0)
{
  return 0;
}

int other_formal(const struct P *q, const struct P *o, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(*q) && p == o)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1)) // <- here
    CERASTES_ENSURES(r, cerastes_reads(*q) && r == 0)
{
  return 0;
}

int global_whole_over(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g) && p == &g)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(g) && r > 1)
{
  (void)p;
  return g.x; // <- here
}

int global_member_over(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g.x) && p == &g)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(g.x) && r > 1)
{
  (void)p;
  return g.x; // <- here
}

int loaded_over(const struct H *s, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(s->h) && cerastes_reads(*s->h) && p == s->h)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(s->h) && cerastes_reads(*s->h) && r > 1)
{
  (void)p;
  return s->h->x; // <- here
}

int cell_of_other_over(const struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(*q) && p == q)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(*q) && r > 1)
{
  (void)p;
  return q->x; // <- here
}

void guard_other_element(const struct P *p, const struct P *q)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2) && (p[0].y <= 0 || cerastes_reads(*q)))
    CERASTES_REQUIRES(p[1].y > 0 && cerastes_forall(x_pos, q, 1)) // <- here
{
}

void guard_other_load(const struct H *s, const struct P *q)
    CERASTES_REQUIRES(cerastes_reads(s->h) && cerastes_reads(*s->h) && cerastes_reads(s->o) && cerastes_reads(*s->o) && (s->h->y <= 0 || cerastes_reads(*q)))
    CERASTES_REQUIRES(s->o->y > 0 && cerastes_forall(x_pos, q, 1)) // <- here
{
}
