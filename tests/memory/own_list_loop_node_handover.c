// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 14 (the program of the retired pin negative/own_list_reject_loop_site_handover_node.c, whose form now verifies): the hand-over of a block site over a NODE (`take(n)`, whose site closure covers the list leaf `n->next`) inside a loop, `n` declared by the body
// Pre-registered from record 0073 item 14 and F3, before any run; verifies in both modes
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
