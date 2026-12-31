#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; long n; };
struct one { const int x; int y; };
void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));
void look(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p));
int *get(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
int main(void)
{
  struct one v[3] = {{1, 2}, {3, 4}, {5, 6}};
  struct one *c = &v[0];
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_INVARIANT(c == &v[0])
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].y = 9; c->y = 8; i++; }
  CERASTES_CHECK(v[0].y == 2); // wrong
  return 0;
}
