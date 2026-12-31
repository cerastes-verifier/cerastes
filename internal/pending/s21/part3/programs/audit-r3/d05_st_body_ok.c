#include <cerastes.h>
#include <stdlib.h>
struct in { int *z CERASTES_OWNING; int n; };
struct hdr { int *x CERASTES_OWNING; struct in *peek; int n; };
int f(void)
{
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  struct hdr **pw = &w;
  struct hdr *t = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (t == NULL) {
    free(w->x);
    free(w);
    return 0;
  }
  struct in *k = (struct in *)calloc(1, sizeof(struct in));
  t->peek = k;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w != NULL)
  CERASTES_INVARIANT(w == NULL || w->n == 0)
  CERASTES_INVARIANT(w == NULL || w->n != 0 || cerastes_owns_block(t))
  CERASTES_INVARIANT(t->peek == NULL || cerastes_owns_block(t->peek))
  CERASTES_INVARIANT(t->peek == NULL || t->peek->n == 0)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (t->peek != NULL) {
      t->peek->n = 0;
    }
    i = i + 1;
  }
  if (k != NULL) {
    free(k->z);
    free(k);
  }
  free(t->x);
  free(t);
  (void)pw;
  if (w != NULL) {
    free(w->x);
    free(w);
  }
  return 0;
}
