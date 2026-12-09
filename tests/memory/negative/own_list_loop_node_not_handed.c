// expect: error leak @ L40
// mode: c23, c++20
// twin: tests/memory/own_list_loop_node_handover.c
// Pins: 0073 item 14: the loop allocates and fills the node and never hands it over: one `leak` at the body's closing brace
// Pre-registered from record 0073 item 14, before any run; one error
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
    i++;
  }  // <- here
}
