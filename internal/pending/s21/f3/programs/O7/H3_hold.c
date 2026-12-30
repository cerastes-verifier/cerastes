#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
struct hold { int *p; };
static void bumph(struct hold *h)
  CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->p))
  CERASTES_ENSURES(cerastes_owns(*h) && cerastes_owns(*h->p) && h->p == cerastes_old(h->p))
{ *h->p = 5; }
int main(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int z = 0;
  touch(&z);
  a.b->k = 1; struct hold h = { &a.b->k };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    h.p = &a.b->k; bumph(&h);
    z = i;
    i = i + 1;
  }
  
  free(a.b);
  a.b = NULL;
  return 0;
}
