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

struct S { int n; int a[4]; };
static const struct S C = {4, {5, 6, 7, 8}};
int main(void)
{
  struct S *p = (struct S *)malloc(sizeof(struct S));
  if (p == NULL) { return 0; }
  p->n = 0; p->a[0] = 0; p->a[1] = 0; p->a[2] = 0; p->a[3] = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { p->a[i] = C.a[i]; p->n = C.n; i++; }
  free(p);
  return 0;
}
