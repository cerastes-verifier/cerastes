// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/fields/f04.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// CONTROL: a right program; any2(&t, 1) returns the empty box's null pointer.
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

static int *any2(struct two *t, int k)
    CERASTES_REQUIRES(cerastes_reads(*t) && (t->a.p == NULL || cerastes_reads(*t->a.p)) && (t->b.p == NULL || cerastes_reads(*t->b.p)))
    CERASTES_ENSURES(r, cerastes_reads(*t) && (t->a.p == NULL || cerastes_reads(*t->a.p)) && (t->b.p == NULL || cerastes_reads(*t->b.p)) && r == (k ? t->b.p : t->a.p))
{
  if (k) {
    return get(&t->b);
  }
  return get(&t->a);
}
int main(void)
{
  struct two t = {};
  put(&t.a, 1);
  int *p = any2(&t, 1);
  clr(&t.b);
  int r = p ? *p : 0;
  clr(&t.a);
  return r;
}
