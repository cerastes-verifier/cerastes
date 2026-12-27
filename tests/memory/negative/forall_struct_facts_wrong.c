// expect: error division-by-zero @ L32
// expect: error division-by-zero @ L43
// expect: error division-by-zero @ L50
// expect: error division-by-zero @ L61
// expect: error division-by-zero @ L72
// mode: c23, c++20
// twin: tests/memory/forall_struct_facts.c
// Pins: 0082 items 4 and 5 (F1a) twin: the clause about p[0].x does not give p[1].x (with p[1].x tied at p[0].x's slot it would verify); reads(p->x) keeps nothing of y; without q == p the clause over q gives nothing about p; the clause over a structure P says nothing about a structure R of the same layout; `keep_head`: a range with a base offset keeps nothing of the slot below it, which an owned alias holds
// Pre-registered from record 0082 items 4 and 5 (F1a), before the code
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
CERASTES_PURE bool x_div(int i, const struct P *p, int n) { return !(0 <= i && i < n) || 100 / p[i].x >= 0; }
CERASTES_PURE bool first_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n && i == 0) || p[i].x > 0;
}
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
CERASTES_PURE bool y_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].y > 0; }
CERASTES_PURE bool y_div(int i, const struct P *p, int n) { return !(0 <= i && i < n) || 100 / p[i].y >= 0; }
int slot_second(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(first_pos, p, n))
    CERASTES_REQUIRES(100 / p[1].x >= 0) // <- here
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)p;
  (void)n;
  return 1;
}

void keep_x_only(struct P *p)
    CERASTES_REQUIRES(cerastes_reads(p->x) && cerastes_owns(p->y) && cerastes_forall(y_pos, p, 1))
    CERASTES_REQUIRES(100 / p->y >= 0)
    CERASTES_ENSURES(cerastes_reads(p->x) && cerastes_owns(p->y) && cerastes_forall(y_div, p, 1)) // <- here
{
  p->y = 0;
}

int two_blocks(const struct P *p, const struct P *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 1 <= n && cerastes_forall(x_pos, q, n))
    CERASTES_REQUIRES(cerastes_forall(x_div, p, n)) // <- here
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && r == 1)
{
  (void)p;
  (void)q;
  (void)n;
  return 1;
}

int two_types(const struct P *p, const struct R *s, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(s, n) && 1 <= n && cerastes_forall(x_pos, p, n))
    CERASTES_REQUIRES(100 / s[0].x >= 0) // <- here
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(s, n) && r == 1)
{
  (void)p;
  (void)s;
  (void)n;
  return 1;
}

void keep_head(const struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(2 <= n && cerastes_reads_range(p + 1, n - 1) && cerastes_owns_range(q, 1) && q == p && cerastes_forall(x_pos, q, 1) && cerastes_forall(x_pos, p + 1, n - 1))
    CERASTES_ENSURES(cerastes_reads_range(p + 1, n - 1) && cerastes_owns_range(q, 1) && cerastes_forall(x_pos, p + 1, n - 1) && cerastes_forall(x_div, q, 1)) // <- here
{
  (void)p;
  (void)n;
  q[0].x = 0;
}
