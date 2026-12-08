// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 8 'Loops' (the D7 re-read, the refusal's depth accounting): a call whose callee's `requires` holds a block site over a list in a `for` loop's INIT clause (`for (i = stack_dispose_r(s); ...)`) is outside the loop (the init runs once): it verifies; the refusal starts counting at the loop's condition, step and body
// Pre-registered from the D7 re-read probe a11_forinit.c (verified), before any run in the tests tree; verifies in both modes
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
  for (i = stack_dispose_r(s); i < 3; i++) {
  }
}
