#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_push_first(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  s->head = (struct node *)malloc(sizeof(struct node));
  if (s->head == NULL) {
    abort();
  }
  s->head->next = NULL;
  s->head->value = value;
}

void node_free_last(struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n) && n->next == NULL)
{
  free(n);
}
