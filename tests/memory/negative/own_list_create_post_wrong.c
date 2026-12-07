// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/own_list_create_release.c
// Pins: 0071 item 4: `create_stack` claims a non-null head: the clause after the site reads `r->head`, whose value is the null just stored
// Pre-registered from record 0071 item 4, before any run; one error: `postcondition` at the `return` (the list instance over `r->head` is folded null with no row, then the pure clause fails)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *create_stack(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head != NULL)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  return s;  // <- here
}
