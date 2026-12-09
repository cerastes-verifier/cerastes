// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2 and 8 (a `bool`): a node `flagged` with one link and an owning `bool *` member, a payload of ONE a `bool` object: the clause `p.val != null ==>` the block clause of that leaf (its token and liveness at `write`, offset 0, its one cell); `flagged_push` writes the object and stores it, the fold on demand at the `return` runs the payload's rows, the dispose loop frees the object and the node
// Pre-registered from record 0073 items 1, 2 and 8 (a payload is one integer type, `bool`, an enumeration and `char` included), before any run, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

#include <stdbool.h>
struct flagged {
  CERASTES_OWNING struct flagged *next;
  CERASTES_OWNING bool *val;
};

struct flagged *flagged_push(struct flagged *rest, int v)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct flagged *c = (struct flagged *)malloc(sizeof(struct flagged));
  if (c == NULL) {
    abort();
  }
  bool *n = (bool *)malloc(sizeof(bool));
  if (n == NULL) {
    abort();
  }
  *n = true;
  (void)v;
  c->next = rest;
  c->val = n;
  return c;
}

void flagged_dispose(struct flagged *c)
    CERASTES_REQUIRES(c == NULL || cerastes_owns_block(c))
{
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    struct flagged *next = c->next;
    bool *val = c->val;
    free(val);
    free(c);
    c = next;
  }
}
