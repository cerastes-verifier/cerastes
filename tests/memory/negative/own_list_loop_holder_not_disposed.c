// expect: error leak @ L43
// mode: c23, c++20
// twin: tests/memory/own_list_loop_holder_per_iteration.c
// Pins: 0073 item 14 and S59 (l) `not_disposed_fail`: the loop creates and fills the holder and does not dispose it: the back edge's token row: one `leak` at the body's closing brace
// Pre-registered from record 0073 item 14, before any run; one error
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
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct stack *s = (struct stack *)malloc(sizeof(struct stack));
    if (s == NULL) {
      abort();
    }
    s->head = NULL;
    i++;
  }  // <- here
}
