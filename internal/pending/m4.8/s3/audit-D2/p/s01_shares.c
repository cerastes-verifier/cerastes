#include <cerastes.h>
#include <stdlib.h>
struct one { int m; };
struct xyz { int x; int y; int z; };
struct arr3 { int a[4]; int n; int m; };
void keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) { }
void keepx(const struct xyz *p) CERASTES_REQUIRES(cerastes_reads(p->x)) { }
void lend(const int *p, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { }
/* 1: verifies by the page */
int a_plain_loop(const int *p, int n) CERASTES_REQUIRES(2 <= n && n <= 9 && cerastes_reads_range(p, n))
{
  keep(&p[0]);
  int c = 0; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= c && c <= i)
  CERASTES_DECREASES(n - i)
  while (i < n) { if (p[i] == 0) { c = c + 1; } i = i + 1; }
  return c;
}
/* 2: two ranges, lend after a keep */
void b_two_ranges(const int *p, const int *q, int n) CERASTES_REQUIRES(2 <= n && cerastes_reads_range(p, n) && cerastes_reads_range(q, n))
{ keep(&p[0]); lend(p, n); }
/* 3: loop beside reads(*x) */
int c_loop_reads_x(const int *p, int n, const int *x) CERASTES_REQUIRES(2 <= n && n <= 9 && cerastes_reads_range(p, n) && cerastes_reads(*x))
{
  keep(&p[0]);
  int c = 0; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= c && c <= i)
  CERASTES_DECREASES(n - i)
  while (i < n) { if (p[i] == 0) { c = c + 1; } i = i + 1; }
  return c;
}
/* 4: loop beside owns(*acc) */
int d_loop_owns_acc(const int *p, int n, struct one *acc) CERASTES_REQUIRES(2 <= n && n <= 9 && cerastes_reads_range(p, n) && cerastes_owns(*acc))
{
  keep(&p[0]);
  int c = 0; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= c && c <= i)
  CERASTES_DECREASES(n - i)
  while (i < n) { if (p[i] == 0) { c = c + 1; } i = i + 1; }
  return c;
}
/* 5: loop over structures with three ints */
int e_loop_xyz(const struct xyz *p, int n) CERASTES_REQUIRES(2 <= n && n <= 9 && cerastes_reads_range(p, n))
{
  keepx(&p[0]);
  int c = 0; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= c && c <= i)
  CERASTES_DECREASES(n - i)
  while (i < n) { if (p[i].y == 0) { c = c + 1; } i = i + 1; }
  return c;
}
/* 6: loop over the array member of a structure with three */
int f_loop_arr3(const struct arr3 *p) CERASTES_REQUIRES(cerastes_reads(*p))
{
  keep(&p->a[0]);
  int c = 0; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= c && c <= i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { if (p->a[i] == 0) { c = c + 1; } i = i + 1; }
  return c;
}
/* 7: three keeps, two loops */
int g_three_keeps_two_loops(const int *p, int n) CERASTES_REQUIRES(2 <= n && n <= 9 && cerastes_reads_range(p, n))
{
  keep(&p[0]); keep(&p[1]); keep(&p[0]);
  int c = 0; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= c && c <= i)
  CERASTES_DECREASES(n - i)
  while (i < n) { if (p[i] == 0) { c = c + 1; } i = i + 1; }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n)
  CERASTES_DECREASES(n - j)
  while (j < n) { if (p[j] == 1) { c = 0; } j = j + 1; }
  return c;
}
/* 8: a structure copy beside a third object */
void h_copy_third(struct xyz *d, const struct xyz *s, const struct xyz *t) CERASTES_REQUIRES(cerastes_owns(*d) && cerastes_reads(*s) && cerastes_reads(*t))
{ keepx(s); *d = *s; }
void h2_copy(struct xyz *d, const struct xyz *s) CERASTES_REQUIRES(cerastes_owns(*d) && cerastes_reads(*s))
{ keepx(s); *d = *s; }
