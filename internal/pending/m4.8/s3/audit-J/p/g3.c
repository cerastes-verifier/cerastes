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
CERASTES_PURE bool ny(int i, const struct one *a, int n) { return !(0 <= i && i < n) || a[i].y >= 0; }
CERASTES_PURE bool npos(int i, const struct one *a, int n) { return !(0 <= i && i < n) || a[i].x >= 0; }
void eatr(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n));
void eats(const char *p) CERASTES_REQUIRES(cerastes_string(p));
void looks(const char *p) CERASTES_REQUIRES(cerastes_string(p)) CERASTES_ENSURES(cerastes_string(p));
static const int tab[2] = {1, 2};
int main(void)
{
  const int t[2] = {1, 2};
  int *h = (int *)malloc(sizeof(int));
  if (h == NULL) { return 0; }
  *h = 3;
  int c = 0;
  const int *p = c ? t : h;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(*h == (i > 0 ? 4 : 3))
  CERASTES_INVARIANT(i > 5 || cerastes_forall(nn, t, 2))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { look(p); *h = 4; i++; }
  free(h);
  return 0;
}
