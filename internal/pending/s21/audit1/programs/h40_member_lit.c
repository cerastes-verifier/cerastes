#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_live(x) && r == 0)
{ (void)x; return 0; }
void watchc(const char *x) CERASTES_REQUIRES(cerastes_live(x)) { (void)x; }
static const int K[4] = {1, 2, 3, 4};
static int flag(void) CERASTES_ENSURES(r, r == 0 || r == 1) { return 1; }

struct N { const char *name; int n; };
int main(void)
{
  struct N *p = (struct N *)malloc(sizeof(struct N));
  if (p == NULL) { return 0; }
  p->name = "abc"; p->n = 0;
  int i = 0; int t = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { const char *q = p->name; t = *q; p->n = i; i++; }
  free(p);
  return t - t;
}
