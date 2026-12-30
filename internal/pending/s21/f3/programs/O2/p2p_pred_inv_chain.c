// p2p_pred_inv_chain.c
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
CERASTES_PREDICATE bool leafp(struct leaf *p)
{
  return p != NULL && cerastes_owns_block(p) && p->k == 5;
}
int f(int c)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  a.b->k = 5;
  CERASTES_FOLD(leafp(a.b));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.b == NULL || leafp(a.b))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL && c != 0) {
      CERASTES_UNFOLD(leafp(a.b));
      free(a.b->x);
      free(a.b);
      a.b = NULL;
    }
    i = i + 1;
  }
  int r = 0;
  if (a.b != NULL) {
    CERASTES_UNFOLD(leafp(a.b));
    r = a.b->k;
    CERASTES_CHECK(r == 5);
    free(a.b->x);
    free(a.b);
    a.b = NULL;
  }
  return r;
}
