#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
struct leaf **gq;
static void clear(void)
  CERASTES_REQUIRES(cerastes_owns(gq) && cerastes_owns(*gq))
  CERASTES_ENSURES(cerastes_owns(gq) && cerastes_owns(*gq) && gq == cerastes_old(gq) && *gq == NULL)
{ *gq = NULL; }
int main(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int z = 0;
  touch(&z);
  gq = &a.b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    gq = &a.b; struct leaf *n = a.b; free(n); clear(); n = NULL;
    
    i = i + 1;
  }
  gq = NULL;
  free(a.b);
  a.b = NULL;
  return 0;
}
