// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2 and 8 (an enumeration value): a node `shade` with one link and an owning `enum color *` member, a payload of ONE an enumeration value object: the clause `p.val != null ==>` the block clause of that leaf (its token and liveness at `write`, offset 0, its one cell); `shade_push` writes the object and stores it, the fold on demand at the `return` runs the payload's rows, the dispose loop frees the object and the node
// Pre-registered from record 0073 items 1, 2 and 8 (a payload is one integer type, `bool`, an enumeration and `char` included), before any run, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

enum color {
  RED,
  GREEN,
  BLUE
};

struct shade {
  CERASTES_OWNING struct shade *next;
  CERASTES_OWNING enum color *val;
};

struct shade *shade_push(struct shade *rest, int v)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct shade *c = (struct shade *)malloc(sizeof(struct shade));
  if (c == NULL) {
    abort();
  }
  enum color *n = (enum color *)malloc(sizeof(enum color));
  if (n == NULL) {
    abort();
  }
  *n = GREEN;
  (void)v;
  c->next = rest;
  c->val = n;
  return c;
}

void shade_dispose(struct shade *c)
    CERASTES_REQUIRES(c == NULL || cerastes_owns_block(c))
{
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    struct shade *next = c->next;
    enum color *val = c->val;
    free(val);
    free(c);
    c = next;
  }
}
