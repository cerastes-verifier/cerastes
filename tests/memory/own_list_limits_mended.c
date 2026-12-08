// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 listed limits and item 6, the three mends: a dereference through a loaded pointer is read through a local (`h->value`, an inserted `unfold`); a `switch`'s condition through a local (`int k = n->value; switch (k)`); `&n->value` after a written `CERASTES_UNFOLD` (the address of a member gets no inserted `unfold`)
// Pre-registered from record 0071 item 6 and its listed limits, before any run; verifies in both modes once Part B builds items 6 and 9; UNSURE about `node_addr` (a pointer to a member of an open node read at the `return`: if it fails for a reason of its own it is dropped from the three limit pins too)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_head_value(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *h = s->head;
  int v = h->value;
  return v;
}

int node_switch(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int k = n->value;
  switch (k) {
    case 0:
      return 0;
    default:
      return 1;
  }
}

int node_addr(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  int *p = &n->value;
  return *p;
}
