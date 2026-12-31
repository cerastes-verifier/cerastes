// p2r_pure_local_ptr_chain.c
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
CERASTES_PURE int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}
int f(int c)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  a.b->k = 5;
  int *pk = &a.b->k;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.b == NULL || (pk == &a.b->k && get(pk) == 5))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL && c != 0) {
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
