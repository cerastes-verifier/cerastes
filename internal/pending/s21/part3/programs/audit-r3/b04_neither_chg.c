#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int *peek; int n; };
int f(void)
{
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  struct hdr **p2 = &w;
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 1;
  }
  struct hdr o = {NULL, NULL, 0};
  o.peek = q;
  struct hdr *po = &o;
  struct hdr **pw = &po;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(*pw == NULL || (*pw)->peek == NULL || cerastes_owns_block((*pw)->peek))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (w != NULL) {
      i = i + 0;
    }
    if (i == 1) {
      pw = p2;
    }
    i = i + 1;
  }
  free(q);
  (void)p2;
  (void)pw;
  if (w != NULL) {
    free(w->x);
    free(w);
  }
  return 0;
}
