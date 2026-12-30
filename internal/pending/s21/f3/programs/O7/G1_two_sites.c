#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static struct mid g;
int main(void)
{
  g.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  struct mid c = { NULL, 0 };
  c.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (c.b != NULL) { c.b->k = 7; c.b->x = (int *)malloc(sizeof(int)); }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (c.b != NULL && c.b->x != NULL) { *c.b->x = i; }
    g.m = i;
    i = i + 1;
  }
  CERASTES_CHECK(c.b == NULL || c.b->k == 7);
  free(g.b);
  g.b = NULL;
  if (c.b != NULL) { free(c.b->x); }
  free(c.b);
  c.b = NULL;
  return 0;
}
