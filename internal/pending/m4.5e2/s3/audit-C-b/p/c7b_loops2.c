// audit C-b item 7: the cell place's "not inside r" guard, entry splits, two read places, assigned k/n at the return
#include <cerastes.h>
void take1(int *q) CERASTES_REQUIRES(cerastes_owns(*q));
int w_cell_inside_keeps(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && cerastes_reads(*q) && 2 <= n && n <= 100 && *q == 5)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && cerastes_reads(*q))
{ int i = 0; int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i) CERASTES_DECREASES(n - i) while (i < n) { if (p[1 + i] == *q) { s++; } i++; }
  CERASTES_CHECK(*q == 6); /* W L9 */
  return s; }
int ok_cell_inside(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && cerastes_reads(*q) && 2 <= n && n <= 100 && *q == 5 && p[1] == 4)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && cerastes_reads(*q))
{ int i = 0; int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i) CERASTES_DECREASES(n - i) while (i < n) { if (p[1 + i] == *q) { s++; } i++; }
  CERASTES_CHECK(*q == 5 && p[1] == 4);
  return s; }
int w_owns_cell_beside(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && cerastes_owns(*q) && 2 <= n && n <= 100 && *q == 5 && p[1] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && cerastes_owns(*q))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) { *q = i; i++; }
  CERASTES_CHECK(*q == 5); /* W L23: the loop wrote *q */
  return 0; }
int ok_owns_cell_beside(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && cerastes_owns(*q) && 2 <= n && n <= 100 && *q == 5 && p[1] == 4 && p[n] == 3)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && cerastes_owns(*q))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) { *q = i; i++; }
  CERASTES_CHECK(p[1] == 4 && p[n] == 3);
  return 0; }
int w_owns_range_written_keeps(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && cerastes_owns(*q) && 2 <= n && n <= 100 && *q == 5 && p[1] == 4 && p[n] == 3)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && cerastes_owns(*q))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) { p[n] = i; i++; }
  CERASTES_CHECK(p[n] == 3); /* W L37: the loop wrote p[n] */
  return 0; }
int w_two_reads_callee_eats(const int *p, const int *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && cerastes_reads_range(q + 2, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && cerastes_reads_range(q + 2, n))
{ int i = 0; int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= s && s <= i) CERASTES_DECREASES(n - i) while (i < n) { if (p[1 + i] == q[2 + i]) { s++; } i++; }
  return s; }
void ok_k_assigned_ret(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 1 <= k && k <= 100 && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n))
{ (void)p; k = 0; n = 0; }
void w_k_assigned_ret(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 1 <= k && k <= 100 && 2 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n))
{ take1(&p[k]); k = k + 1; n = n - 1;
} /* W L52: p[k] of the entry k was given away */
int w_struct_loop(int n);
struct P { int x; int y; };
int w_s_keep(struct P *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 2 <= n && n <= 100 && p[k].x == 5 && p[k + n - 1].y == 6)
    CERASTES_ENSURES(r, cerastes_owns_range(p + k, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) { p[k + i].y = 0; i++; }
  CERASTES_CHECK(p[k + n - 1].y == 6); /* W L60 */
  return 0; }
void w_s_below(struct P *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 1 <= k && k <= 100 && 2 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) {
    p[k + i - 1].y = 0; /* W L67 */
    i++; } }
void ok_s_fill(struct P *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) { p[k + i].y = 0; p[k + i].x = 1; i++; } }
