#include "k.h"
void fz(int v, const char *c)
    CERASTES_REQUIRES(0 <= v && v < 100 && cerastes_reads(*c))
{
  struct B *p = (struct B *)calloc(1, sizeof(struct B));
  if (p == NULL) { return; }
  struct B *q = (struct B *)calloc(1, sizeof(struct B));
  if (q == NULL) { free(p); return; }
  p->a[2] = v;
  q->a[2] = v + 1;
  keep_slot(&q->a[1]);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4) CERASTES_DECREASES(4 - i) while (i < 4) {
    int w = p->a[i] + q->a[i];
    CERASTES_CHECK(i != 2 || w == v + v + 1);
    i++;
  }
  CERASTES_CHECK(p->a[2] == v && q->a[2] == v); // <- false
  free(p);
  abort();
}
