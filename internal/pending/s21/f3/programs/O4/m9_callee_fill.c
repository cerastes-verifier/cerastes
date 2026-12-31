// right: each iteration a callee fills a.b->x, the loop uses it, frees it and stores NULL
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

void fill(struct leaf *p)
    CERASTES_REQUIRES(cerastes_owns(p->x))
    CERASTES_ENSURES(cerastes_owns(p->x) && (p->x == NULL || cerastes_owns_block(p->x)))
{
  p->x = (int *)malloc(sizeof(int));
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
    fill(a.b);
    free(a.b->x);
    a.b->x = NULL;
    a.m = i;
    i = i + 1;
  }
  free(a.b);
  a.b = NULL;
  return 0;
}
