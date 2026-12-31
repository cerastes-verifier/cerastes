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
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) { return 0; }
  v->n = 7;
  struct buf **pv = &v;
  struct buf t = {NULL, 5};
  int k[2] = {1, 0};
  v->data = (int *)malloc(sizeof(int));
  if (v->data != NULL) { *v->data = 1; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct buf q = {NULL, i}; t.n = q.n; look(&k[0]); look(&k[1]); k[1] = 4;
    i++;
  }
  CERASTES_CHECK(k[1] == 0); // wrong
  free(v->data);
  free(v);
  return 0;
}
