#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
struct box { struct mid *h CERASTES_OWNING; };
int main(void)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  struct box s = { NULL };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(s.h == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 2) { s.h = v; v = NULL; break; }
    i = i + 1;
  }
  if (v != NULL) { free(v->b); free(v); }
  if (s.h != NULL) { free(s.h->b); free(s.h); s.h = NULL; }
  return 0;
}
