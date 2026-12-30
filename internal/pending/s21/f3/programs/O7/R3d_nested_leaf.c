#include <cerastes.h>
#include <stdlib.h>
struct in { int *x CERASTES_OWNING; int k; };
struct leaf { int q; struct in s; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }

int main(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b != NULL) { a.b->s.x = (int *)malloc(sizeof(int)); free(a.b->s.x); }
  int z = 0;
  touch(&z);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) { free(a.b); a.b = NULL; }
    z = i;
    i = i + 1;
  }
  free(a.b);
  a.b = NULL;
  
  return 0;
}
