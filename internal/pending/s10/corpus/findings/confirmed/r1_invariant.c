// Own program (S10 corpus): exit status 3 beside the `lifetime` error. The invariant does not relate p to t->a.p, so an
// error at the read is expected; the internal failure beside it is not.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct box { int *p CERASTES_OWNING; };
struct two { struct box a; struct box b; };
static void clr(struct box *b)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b) && b->p == NULL)
{
  free(b->p);
  b->p = NULL;
}
static int *get(struct box *b)
    CERASTES_REQUIRES(cerastes_reads(*b) && (b->p == NULL || cerastes_reads(*b->p)))
    CERASTES_ENSURES(r, cerastes_reads(*b) && (b->p == NULL || cerastes_reads(*b->p)) && r == b->p)
{
  return b->p;
}
int run(struct two *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  int *p = get(&t->a);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_owns(*t) && p == t->a.p)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    clr(&t->b);
    i++;
  }
  return p != NULL ? *p : 0;
}
