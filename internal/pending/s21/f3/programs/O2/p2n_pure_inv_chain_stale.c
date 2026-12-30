// p2n_pure_inv_chain_stale.c
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
CERASTES_PURE int kof(const struct leaf *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return p->k;
}
int f(int c)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  a.b->k = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.b == NULL || kof(a.b) == 5)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL && c == 2) {
      a.b->k = 9;
    }
    if (a.b != NULL && c == 1) {
      free(a.b->x);
      free(a.b);
      a.b = NULL;
    }
    i = i + 1;
  }
  int r = 0;
  if (a.b != NULL) {
    r = a.b->k;
    CERASTES_CHECK(r == 5);
    free(a.b->x);
    free(a.b);
    a.b = NULL;
  }
  return r;
}
