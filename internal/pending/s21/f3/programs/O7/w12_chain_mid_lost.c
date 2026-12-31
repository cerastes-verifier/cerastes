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
  struct top a = { NULL, 0 };
  a.h = (struct mid *)calloc(1, sizeof(struct mid));
  if (a.h != NULL) { a.h->b = (struct leaf *)calloc(1, sizeof(struct leaf)); }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 7) { if (a.h != NULL) { a.h->b = NULL; } }
    if (i == 1) { free(a.h); a.h = NULL; }
    i = i + 1;
  }
  if (a.h != NULL) { free(a.h->b); }
  free(a.h); a.h = NULL;
  return 0;
}
