// expect: error uninitialized @ L29
// mode: c23, c++20
// twin: tests/memory/own_list_trailing_position.c
// Pins: 0071 items 1 and 8 with the attribute after the declarator: `value` never written
// Pre-registered from record 0071 items 1 and 8, before any run; one error: `uninitialized` at the closing brace
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next CERASTES_OWNING;
  int value;
};

struct stack {
  struct node *head CERASTES_OWNING;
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
  (void)value;
  s->head = n;
}  // <- here
