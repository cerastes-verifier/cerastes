// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 8: the node is freed after it is linked in: the hand-over finds no token for the block `s->head` points to
// Pre-registered from record 0071 item 8, before any run; one error: `permission` at the closing brace ("`stack_push` returns without owning the node `s->head` points to")
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->value = value;
  s->head = n;
  free(n);
}  // <- here
