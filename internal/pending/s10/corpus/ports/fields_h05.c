// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/fields/h05.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 59: a borrow from before a loop; a later turn frees it through both().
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

static int run(struct two *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  struct box *x = &t->a;
  int *p = get(x);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_owns(*t))
  CERASTES_DECREASES(2 - i)
  for (; i < 2; i++) {
    clr(&t->b);
    if (i != 0) {
      both(t);
    }
  }
  return p ? *p : 0;
}
int main(void)
{
  struct two t = {};
  put(&t.a, 1);
  return run(&t);
}
