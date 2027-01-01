// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/fields/f07.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the list is one owning link to a node of another type, not a recursive list.
// Wrong, at line 69: a loop re-aims a field pointer at the next node; a callee frees that node; the pointer is read.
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

struct leaf { struct box a; };
struct nd { struct box a; struct leaf *next CERASTES_OWNING; };

static void free_nd(struct nd *n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && n->next == NULL)
{
  if (n->next != NULL) {
    clr(&n->next->a);
    free(n->next);
    n->next = NULL;
  }
}

static int run(struct nd *n)
    CERASTES_REQUIRES(cerastes_owns(*n) && n->next != NULL)
    CERASTES_ENSURES(cerastes_owns(*n))
{
  struct box *a = NULL;
  struct box *c = &n->a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_owns(*n) && n->next != NULL && (i == 0 ? c == &n->a : c == &n->next->a))
  CERASTES_INVARIANT((i == 0 && a == NULL) || (i == 1 && a == &n->a) || (i == 2 && a == &n->next->a))
  CERASTES_DECREASES(2 - i)
  for (; i < 2; i++) {
    a = c;
    c = &n->next->a;
  }
  free_nd(n);
  if (a == NULL) {
    return 0;
  }
  int *p = get(a);
  return p ? *p : 0;
}
int main(void)
{
  struct nd n = {};
  n.next = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (n.next == NULL) {
    return 1;
  }
  put(&n.next->a, 1);
  return run(&n);
}
