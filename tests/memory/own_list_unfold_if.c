// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, the condition of an `if`: `if (n->value > 0)` over a parameter and over a local, and `n != NULL && n->value > 0` over a node that may be null (the inserted `unfold` stands before the whole condition and its `n != NULL` guard keeps the null case away; the read is legal under the short circuit); both `return`s fold the node back
// Pre-registered from record 0071 items 5, 6 and 8, before any run; verifies in both modes once Part B builds item 6
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int node_sign(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->value > 0) {
    return 1;
  }
  return 0;
}

int node_positive(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n != NULL && n->value > 0) {
    return 1;
  }
  return 0;
}

int stack_sign(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *h = s->head;
  if (h->value > 0) {
    return 1;
  }
  return 0;
}
