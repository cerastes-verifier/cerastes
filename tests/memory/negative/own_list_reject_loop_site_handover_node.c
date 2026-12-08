// expect: rejected cerastes-unsupported_expression @ L36
// mode: c23, c++20
// twin: tests/memory/own_list_site_handover_after_loop.c
// Pins: 0071 item 8 'Loops' (the D7 re-read, the node form; home M8): the hand-over of a block site over a NODE (`take(struct node *n)` with `requires(cerastes_owns_block(n))`: the closure of the site covers the list leaf `n->next`) inside a loop is refused at the call like the stack form (own_list_reject_loop_site_handover.c); the same call outside a loop verifies (`g4` of own_list_site_handover_after_loop.c)
// Pre-registered from the D7 re-read probe b8_node_site.c (rejected at the call), before any run in the tests tree; one rejection `unsupported_expression` at `take(n)`
#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
void take(struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
{
  struct node *m = n->next;
  free(n);
  CERASTES_INVARIANT(m == NULL || cerastes_owns_block(m))
  while (m != NULL) {
    struct node *next = m->next;
    free(m);
    m = next;
  }
}
void g(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct node *n = (struct node *)malloc(sizeof(struct node));
    if (n == NULL) {
      abort();
    }
    n->next = NULL;
    n->value = i;
    take(n);
    i++;
  }
}
