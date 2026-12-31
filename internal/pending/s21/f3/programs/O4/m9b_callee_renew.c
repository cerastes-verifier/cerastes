// right: each iteration a callee stores a new block into the member (it asks for the cell only), the loop frees it and stores NULL
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

void fill(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && *pp == NULL)
    CERASTES_ENSURES(cerastes_owns(*pp) && (*pp == NULL || cerastes_owns_block(*pp)))
{
  *pp = (int *)calloc(1, sizeof(int));
}

int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.b != NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *t = NULL;
    fill(&t);
    a.b->x = t;
    free(a.b->x);
    a.b->x = NULL;
    a.m = i;
    i = i + 1;
  }
  free(a.b);
  a.b = NULL;
  return 0;
}
