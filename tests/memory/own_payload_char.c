// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2 and 8 (a `char` (ONE character: a counted `char` block is a string payload, M4.6)): a node `lettered` with one link and an owning `char *` member, a payload of ONE a `char` (ONE character: a counted `char` block is a string payload, M4.6) object: the clause `p.val != null ==>` the block clause of that leaf (its token and liveness at `write`, offset 0, its one cell); `lettered_push` writes the object and stores it, the fold on demand at the `return` runs the payload's rows, the dispose loop frees the object and the node
// Pre-registered from record 0073 items 1, 2 and 8 (a payload is one integer type, `bool`, an enumeration and `char` included), before any run, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct lettered {
  CERASTES_OWNING struct lettered *next;
  CERASTES_OWNING char *val;
};

struct lettered *lettered_push(struct lettered *rest, int v)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct lettered *c = (struct lettered *)malloc(sizeof(struct lettered));
  if (c == NULL) {
    abort();
  }
  char *n = (char *)malloc(sizeof(char));
  if (n == NULL) {
    abort();
  }
  *n = 'a';
  (void)v;
  c->next = rest;
  c->val = n;
  return c;
}

void lettered_dispose(struct lettered *c)
    CERASTES_REQUIRES(c == NULL || cerastes_owns_block(c))
{
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    struct lettered *next = c->next;
    char *val = c->val;
    free(val);
    free(c);
    c = next;
  }
}
