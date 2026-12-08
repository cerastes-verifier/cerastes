// expect: error leak @ L35
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_free.c
// Pins: 0071 items 6 and 12, the form `free(v)` over a list node that has a rest: `free(n)` frees the node (the inserted `unfold` made its block whole: no `invalid-free`) and drops the list `n->next` owns: one `leak` at the closing brace
// Pre-registered from record 0071 items 6 and 12, before any run; one error: `leak` at the closing brace of `stack_take`; the node arrives as a block site, so no `unfold` is inserted for this `free` (the guard's cell test): the unfold of `free(v)` is exercised by `one_node` only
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
  free(n);
}  // <- here
