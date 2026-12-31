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
void g(struct ct *p, int z) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p) && p->t[0] == cerastes_old(p->t[0]) && p->t[1] == cerastes_old(p->t[1]) && (z > 0 ? p->y == 0 : cerastes_forall(nv, p->t, 2)));
int main(void)
{
  struct ct *p = (struct ct *)malloc(sizeof(struct ct));
  if (p == NULL) { return 0; }
  *(int *)&p->t[0] = 3; p->y = 0;
  g(p, 0);
  CERASTES_CHECK(1 == 2); // wrong
  free(p);
  return 0;
}
