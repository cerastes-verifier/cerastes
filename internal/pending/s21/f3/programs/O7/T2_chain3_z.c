#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
struct top { struct mid *h CERASTES_OWNING; int n; };
int main(void)
{
  struct top *w CERASTES_OWNING = (struct top *)calloc(1, sizeof(struct top));
  if (w == NULL) { return 0; }
  w->h = (struct mid *)calloc(1, sizeof(struct mid));
  if (w->h == NULL) { free(w); return 0; }
  w->h->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int z = 0;
  touch(&z);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (w->h != NULL) { w->h->m = i; }
    z = i;
    i = i + 1;
  }
  if (w->h != NULL) { free(w->h->b); }
  free(w->h);
  free(w);
  return 0;
}
