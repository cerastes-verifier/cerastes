// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, a `return`: `return n->value;` over a parameter and `return h->value;` over a local: the `unfold` is inserted before the `return`, whose expression reads the node's cell; the function's end rows then fold the node back (item 8)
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

int node_get(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  return n->value;
}

int stack_get(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *h = s->head;
  return h->value;
}
