// expect: rejected cerastes-unsupported_statement @ L41
// mode: c23, c++20
// twin: tests/memory/own_list_loop_holder_per_iteration.c
// Pins: 0073 item 14 and 'Not built' (home M8): a hand-over by block site inside a loop of a variable the loop neither holds nor declares (`s` is declared before the loop): refused by the reader at the loop keyword, naming M8
// Pre-registered from record 0073 item 14 and 'Not built', before any run; one rejection (UNSURE: the tag and line are edg-backend's expectation: `unsupported_statement` at the loop keyword)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  free(s);
}

void g(void)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {  // <- here
    stack_dispose(s);
    i++;
  }
}
