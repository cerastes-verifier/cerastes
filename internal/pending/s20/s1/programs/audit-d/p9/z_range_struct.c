#include <cerastes.h>
struct P { int x; int y; };
struct T { int a; int b; };
struct Q { struct T t; struct T u; };
struct M { int a[2]; int k; };
struct P ga[4];
void fill(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n) CERASTES_ENSURES(cerastes_owns_range(p, n)) { p[0].x = 4; }
void sete(struct P *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { p->x = 4; }
int tail(struct P *p) CERASTES_REQUIRES(cerastes_owns_range(p, 4)) CERASTES_ENSURES(cerastes_owns_range(p, 4))
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { p[i].x = 1; i++; }
  return 0;
}
