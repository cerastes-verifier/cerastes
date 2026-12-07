// expect: rejected cerastes-unsupported_expression @ L27
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0064 item 2 (an element of a pointer to a structure with an `owning` member is refused): `s->head = n + 1` cannot reach record 0071 item 7's value rule, so item 7's `offset_of(x) == 0` conjunct has no C route now (it is reached again when M4.8 lifts 0064 item 2)
// Pre-registered from record 0071 item 7, before any run; one error: `permission` at the store; UNSURE whether the reader accepts the one-past pointer `n + 1` as a value (a rejection would show as `rejected`, and this test would be re-expected as a pin of that rejection by the orchestrator) First-run correction (question 160, the orchestrator's decision): the build rejects `n + 1` with `unsupported_expression` at the store (0064 item 2), as this line foresaw; the test is now a pin of that rejection.
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_store_past(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 0;
  s->head = n + 1;  // <- here
  free(n);
  free(s);
}
