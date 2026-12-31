#include <cerastes.h>
#include <stdlib.h>
struct in { int *z CERASTES_OWNING; int n; };
struct hdr { int *x CERASTES_OWNING; struct in *peek; int n; };
struct hdr *gw CERASTES_OWNING;
int main(void)
{
  gw = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (gw == NULL) {
    return 0;
  }
  struct hdr *t = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (t == NULL) {
    free(gw->x);
    free(gw);
    gw = NULL;
    return 0;
  }
  struct in *k = (struct in *)calloc(1, sizeof(struct in));
  t->peek = k;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(gw != NULL)
  CERASTES_INVARIANT(gw == NULL || gw->n == 0)
  CERASTES_INVARIANT(gw == NULL || gw->n != 0 || cerastes_owns_block(t))
  CERASTES_INVARIANT(t->peek == NULL || cerastes_owns_block(t->peek))
  CERASTES_INVARIANT(t->peek == NULL || t->peek->n == 0)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (gw != NULL) {
      i = i + 0;
    }
    i = i + 1;
  }
  if (k != NULL) {
    free(k->z);
    free(k);
  }
  free(t->x);
  free(t);
  if (gw != NULL) {
    free(gw->x);
    free(gw);
    gw = NULL;
  }
  return 0;
}
