// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, a declaration with an initializer: `int v = n->value;` over a parameter and over a local loaded from `s->head`: an `unfold` is inserted before the declaration; the later `return v;` dereferences nothing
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
  int v = n->value;
  return v;
}

int stack_get(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *h = s->head;
  int v = h->value;
  return v;
}
