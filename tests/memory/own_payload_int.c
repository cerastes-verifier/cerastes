// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2 and 8 (an `int`): a node `cell` with one link and an owning `int *` member, a payload of ONE an `int` object: the clause `p.val != null ==>` the block clause of that leaf (its token and liveness at `write`, offset 0, its one cell); `cell_push` writes the object and stores it, the fold on demand at the `return` runs the payload's rows, the dispose loop frees the object and the node
// Pre-registered from record 0073 items 1, 2 and 8 (a payload is one integer type, `bool`, an enumeration and `char` included), before any run, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  CERASTES_OWNING struct cell *next;
  CERASTES_OWNING int *val;
};

struct cell *cell_push(struct cell *rest, int v)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  int *n = (int *)malloc(sizeof(int));
  if (n == NULL) {
    abort();
  }
  *n = v;
  (void)v;
  c->next = rest;
  c->val = n;
  return c;
}

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(c == NULL || cerastes_owns_block(c))
{
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    struct cell *next = c->next;
    int *val = c->val;
    free(val);
    free(c);
    c = next;
  }
}
