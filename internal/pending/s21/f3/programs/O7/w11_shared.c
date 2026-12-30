#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
int main(void)
{
  struct mid a = { NULL, 0 };
  struct mid c = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  c.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL || c.b == NULL) { free(a.b); free(c.b); a.b = NULL; c.b = NULL; return 0; }
  int *p = (int *)malloc(sizeof(int));
  a.b->x = p;
  c.b->x = p;
  int z = 0;
  touch(&z);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    free(a.b->x); a.b->x = NULL;
    free(c.b->x); c.b->x = NULL;
    z = i;
    i = i + 1;
  }
  free(a.b); a.b = NULL;
  free(c.b); c.b = NULL;
  return 0;
}
