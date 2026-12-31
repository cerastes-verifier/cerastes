#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; long n; };
struct one { const int x; int y; };
void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));
void look(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p));
int *get(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ne(int i, const struct one *a, int n) { return !(0 <= i && i < n) || a[i].x == 99; }
CERASTES_PURE bool nv(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == 99; }
void gr(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n)) CERASTES_ENSURES(cerastes_reads_range(p, n));
int rd(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);
struct S { int a[3]; int b[3]; };
struct ct { const int t[2]; int y; };
int main(void)
{
  int w[2] = {1, 2};
  struct S s = {{1, 2, 3}, {4, 5, 6}};
  int *x = s.a;
  int *y = s.b;
  int i = 0;
  CERASTES_INVARIANT(cerastes_forall(nv, w, 2) || x < y) // wrong: S
  do { i++; } while (0);
  return s.a[0] * 0 + s.b[0] * 0 + w[0] * 0 + *x * 0 + *y * 0;
}
