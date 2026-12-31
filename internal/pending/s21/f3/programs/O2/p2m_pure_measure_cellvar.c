// p2m_pure_measure_cellvar.c
#include <cerastes.h>
#include <stdlib.h>

struct buf { int *data CERASTES_OWNING; int n; };
CERASTES_PURE int nof(const struct buf *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return p->n;
}
int f(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) { return 0; }
  v->n = 5;
  struct buf **pv = &v;
  struct buf *w = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v != NULL && pv == &v)
  CERASTES_DECREASES(3 - i + 0 * nof(v))
  while (i < 3) {
    if (i == 7) {
      v = w;
    }
    i = i + 1;
  }
  int r = v->n;
  free(v->data);
  free(v);
  v = NULL;
  return r + (pv != NULL) + (w != NULL);
}
