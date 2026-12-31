#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; long n; };
struct one { const int x; int y; };
void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));
void look(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p));
int *get(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
struct ar { const int t[2]; int m[2]; };
void set(struct ar *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { p->m[0] = 0; }
int main(void)
{
  struct ar a = {{1, 2}, {3, 4}};
  struct ar b = {{1, 2}, {3, 4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { set(&a); i++; }
  CERASTES_CHECK(b.m[0] == 3 && b.t[0] == 1);
  CERASTES_CHECK(a.m[0] == 3); // wrong
  return 0;
}
