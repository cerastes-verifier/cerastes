#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct sub { struct leaf *b CERASTES_OWNING; int m; };
struct mid { int u; struct sub s; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }

int main(void)
{
  struct mid a = { 0, { NULL, 0 } };
  a.s.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.s.b != NULL) { a.s.b->x = (int *)malloc(sizeof(int)); free(a.s.b->x); }
  int z = 0;
  touch(&z);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) { free(a.s.b); a.s.b = NULL; }
    z = i;
    i = i + 1;
  }
  free(a.s.b);
  a.s.b = NULL;
  
  return 0;
}
