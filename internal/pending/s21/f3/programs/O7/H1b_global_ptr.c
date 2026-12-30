#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
int *gp;
static void bump(void)
  CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(*gp))
  CERASTES_ENSURES(cerastes_owns(gp) && cerastes_owns(*gp) && gp == cerastes_old(gp))
{ *gp = 5; }
int main(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int z = 0;
  touch(&z);
  a.b->k = 1; gp = &a.b->k;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (gp == &a.b->k) { bump(); }
    z = i;
    i = i + 1;
  }
  gp = NULL;
  free(a.b);
  a.b = NULL;
  return 0;
}
