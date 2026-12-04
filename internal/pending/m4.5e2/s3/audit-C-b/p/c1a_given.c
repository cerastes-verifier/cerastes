// audit C-b item 1: given_result_splits beside a range at an offset: the result (an output atom owns(*result)) equal to p (below the range at p + 1) and inside the range
#include <cerastes.h>
int *pass(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*r) && r == q) { return q; }
void take1(int *q) CERASTES_REQUIRES(cerastes_owns(*q));
int ok_inside(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 2 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n))
{ int *r = pass(&p[1]); *r = 5; CERASTES_CHECK(p[1] == 5); p[2] = 6; return 0; }
int ok_below(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && cerastes_owns(*q) && q == p && 2 <= n && n <= 100 && p[1] == 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n))
{ int *r = pass(q); *r = 5; CERASTES_CHECK(p[0] == 5 && p[1] == 1); take1(r); return 0; }
int w_below_value(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && cerastes_owns(*q) && q == p && 2 <= n && n <= 100 && p[1] == 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n))
{ int *r = pass(q); *r = 5;
  CERASTES_CHECK(p[1] == 5); /* W L17: r is p[0], not p[1] */
  return 0; }
int w_inside_given_away(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 2 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n))
{ int *r = pass(&p[1]); take1(r); return 0;
} /* W L22/23: returns without p[1] */
int w_inside_stale(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 2 <= n && n <= 100 && p[1] == 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n))
{ int *r = pass(&p[1]); *r = 5;
  CERASTES_CHECK(p[1] == 1); /* W L28: the write through r changed p[1] */
  return 0; }
