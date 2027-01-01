// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/fields/g15.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 54: a heap struct's field borrowed, then freed through both().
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
static void put(struct box *b, int v)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b))
{
  int *n = (int *)malloc(sizeof(int));
  if (n != NULL) {
    *n = v;
  }
  clr(b);
  b->p = n;
}
static int *get(struct box *b)
    CERASTES_REQUIRES(cerastes_reads(*b) && (b->p == NULL || cerastes_reads(*b->p)))
    CERASTES_ENSURES(r, cerastes_reads(*b) && (b->p == NULL || cerastes_reads(*b->p)) && r == b->p)
{
  return b->p;
}
static void both(struct two *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t) && t->a.p == NULL && t->b.p == NULL)
{
  clr(&t->a);
  clr(&t->b);
}

int main(void)
{
  struct two *t = (struct two *)calloc(1, sizeof(struct two));
  if (t == NULL) {
    return 1;
  }
  put(&t->a, 1);
  int *p = get(&t->a);
  clr(&t->b);
  both(t);
  int r = p ? *p : 0;
  free(t);
  return r;
}
