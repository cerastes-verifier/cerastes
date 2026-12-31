#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int n; };
int f(void)
{
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  w->n = 1;
  struct hdr **pw = &w;
  struct hdr *t = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (t == NULL) {
    free(w->x);
    free(w);
    return 0;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL || w->n == 0 || cerastes_owns_block(t))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1 && w != NULL) {
      free(w->x);
      free(w);
    }
    i = i + 1;
  }
  free(t->x);
  free(t);
  (void)pw;
  return 0;
}
