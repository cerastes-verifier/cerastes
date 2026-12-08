// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 6, 8 and 12, the form `free(v)`: `one_node` writes a one-node list, folds it with a written `CERASTES_FOLD(cerastes_owns_block(n))` (the null instance below made first, question 563) and frees it: `free(n)` is the first dereference, so the inserted `unfold` opens the list and the block is whole; the null instance it leaves is not a leak (item 12's `x == null ||`); `stack_take` (the node's block site, item 4: the instance spelling beside a stack's site is refused by 0069 item 4's rule, found on the first run) moves the list the node's `next` owns into an empty stack's head (the value rule's second disjunct) and frees the node
// Pre-registered from record 0071 items 6, 7, 8 and 12 and question 563, before any run; verifies in both modes once Part B builds items 6 and 9
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void one_node(int v)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = v;
  CERASTES_FOLD(cerastes_owns_block(n));
  free(n);
}

void stack_take(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL && cerastes_owns_block(n))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  s->head = n->next;
  free(n);
}
