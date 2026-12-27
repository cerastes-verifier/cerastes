// expect: error postcondition @ L31
// expect: error precondition @ L45
// expect: error postcondition @ L53
// expect: error overflow @ L57
// mode: c23, c++20
// twin: tests/memory/forall_struct_two_leaves.c
// Pins: 0082 items 3, 4 and 12 (F1a) twin: a write through an int pointer into the member x breaks the clause over x; a caller whose array breaks the clause through y alone; a callee's clause over x says nothing about y; the sum of two members may overflow, reported at the forall (its note names the line of the function, and its text p[i].x)
// Pre-registered from record 0082 items 3, 4 and 12 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
CERASTES_PURE bool both_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || (p[i].x >= 0 && p[i].y >= 0); }
CERASTES_PURE bool x_nonneg(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x >= 0; }
CERASTES_PURE bool sum_nonneg(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x + p[i].y >= 0; }

void alias_write(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 2)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(x_pos, p, n))
{
  (void)n;
  p[0].x = 1;
  p[1].x = 2;
  int *w = &p[1].x;
  *w = -1;
} // <- here

int first_y(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(both_pos, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r)
{
  (void)n;
  return p[0].y;
}

int one_member(void)
    CERASTES_ENSURES(r, 0 <= r)
{
  struct P v[3] = {{1, 1}, {1, -1}, {1, 1}};
  return first_y(v, 3); // <- here
}

int other_leaf(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(x_nonneg, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r)
{
  (void)n;
  return p[1].y; // <- here
}

void sum_overflow(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_forall(sum_nonneg, p, n)) // <- here
{
  (void)p;
  (void)n;
}
