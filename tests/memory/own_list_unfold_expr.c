// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, an expression statement: `n->value = v;` over a parameter (`(n == NULL || cerastes_owns_block(n)) && n != NULL`, item 5's instance) and over a local loaded from `s->head`: the reader inserts an `unfold` of the list the variable owns before the statement, the write lands in the node's cell, and the return folds the node back one deep (item 8)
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

void node_set(struct node *n, int v)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  n->value = v;
}

void stack_set_head(struct stack *s, int v)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *h = s->head;
  h->value = v;
}
