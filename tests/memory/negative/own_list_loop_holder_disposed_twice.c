// expect: error permission @ L43
// mode: c23, c++20
// twin: tests/memory/own_list_loop_holder_per_iteration.c
// Pins: 0073 item 14: the holder is handed over twice in one iteration: the second hand-over finds the block gone: one `permission` at the second call (UNSURE: whether the first call's fold on demand leaves the second a row that fails with another category or a second error)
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
    stack_dispose(s);
    stack_dispose(s);  // <- here
    i++;
  }
}
