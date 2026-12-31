#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; long n; };
struct one { const int x; int y; };
void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));
void look(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p));
int *get(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }
CERASTES_PURE int cnt(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n) && cerastes_forall(nn, a, n)) { return n; }
struct S { int a[3]; int b[3]; };
int f(const int *p, const int *q, const int *w)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && cerastes_reads_range(w, 2))
    CERASTES_REQUIRES(!(p < q) || cerastes_forall(nn, w, 2))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q) && cerastes_reads_range(w, 2))
{
  return 0;
}
int main(void)
{
  struct S s = {{1, 2, 3}, {4, 5, 6}};
  int w[2] = {1, -2};
  int t = f(s.a, s.b, w); // wrong: s.a < s.b in C's order and w[1] < 0
  int u = f(s.b, s.a, w);
  return (t + u) * 0;
}
