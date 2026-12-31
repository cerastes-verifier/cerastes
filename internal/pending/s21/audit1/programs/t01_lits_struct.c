#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_live(x) && r == 0)
{ (void)x; return 0; }
static const int K[4] = {1, 2, 3, 4};
static int flag(void) CERASTES_ENSURES(r, r == 0 || r == 1) { return 1; }

struct S { char a; char b; char c; int n; };
int main(void)
{
  int t = 0;
  t = "ab"[0]; t = "cd"[0]; t = "ef"[0]; t = "gh"[0]; t = "ij"[0]; t = "kl"[0];
  struct S *p = (struct S *)malloc(sizeof(struct S));
  if (p == NULL) { return 0; }
  p->a = 'a'; p->b = 'b'; p->c = 'c'; p->n = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { p->a = p->b; p->c = "mn"[0]; p->n = i; i++; }
  free(p);
  return t - t;
}
