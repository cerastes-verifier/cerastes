// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, the form `v` as the argument of a parameter that carries an atom in the callee's contract: `node_value(n)` (the callee's `requires` is the node's block site, item 4) over a parameter and over a local loaded from `s->head`: the `unfold` is inserted before the call, so the call finds the node's cells and the list its `next` owns; after the call both are held again and the return folds the node back
// Pre-registered from record 0071 items 4, 6 and 8, before any run; verifies in both modes once Part B builds item 6; `node_value` itself reads `n->value` with its cells given by the site (the guard's cell test: no `unfold`: as in own_list_node_reader.c)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int node_value(struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
    CERASTES_ENSURES(r, cerastes_owns_block(n) && r == n->value && n->next == cerastes_old(n->next))
{
  return n->value;
}

int node_value_param(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = node_value(n);
  return v;
}

int stack_head_value(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *h = s->head;
  int v = node_value(h);
  return v;
}
