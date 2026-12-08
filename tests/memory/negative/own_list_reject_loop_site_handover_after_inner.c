// expect: rejected cerastes-unsupported_expression @ L62
// mode: c23, c++20
// twin: tests/memory/own_list_site_handover_after_loop.c
// Pins: 0071 item 8 'Loops' (the D7 re-read, the refusal's depth accounting; home M8): a call in an OUTER loop AFTER an inner loop has ended: the inner loop's end must not reset the depth of the outer: still a call inside a loop, refused at the call like own_list_reject_loop_site_handover.c (the same hand-over outside every loop verifies: own_list_site_handover_after_loop.c)
// Pre-registered from the D7 re-read probe a4_after_inner.c (rejected at the call), before any run in the tests tree; one rejection `unsupported_expression` at the call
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
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      i++;
    }
    struct stack *s = (struct stack *)malloc(sizeof(struct stack));
    if (s == NULL) {
      abort();
    }
    s->head = NULL;
    stack_dispose(s);
    k++;
  }
}
