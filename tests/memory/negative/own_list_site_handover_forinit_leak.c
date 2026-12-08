// expect: error leak @ L57
// mode: c23, c++20
// twin: tests/memory/own_list_site_handover_forinit.c
// Pins: 0071 item 8 (the D7 re-read): the `for` init no longer hands the stack over (`i = 0`): the block site and `s->head`'s list are held at the function's end rows: `leak`
// Pre-registered from record 0071 item 12, before any run; one error: `leak` at the closing brace of `g` (UNSURE: the line, the `for` start or the closing brace)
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

int stack_dispose_r(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, r == 0)
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  free(s);
  return 0;
}
void g(void)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  for (i = 0; i < 3; i++) {
  }
}
