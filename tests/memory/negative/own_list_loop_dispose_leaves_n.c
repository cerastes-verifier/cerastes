// expect: error termination @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: 0071 item 10 and S58 (m)'s `s58_m_leaves_n_fail.vpr`: a body that opens the list (`n->value = 0` gets the inserted `unfold`) but leaves `n` in place: the back edge's fold on demand closes the node again, the measure does not get smaller: `termination` at the loop keyword (implied measure)
// Pre-registered from record 0071 items 8 and 10, before any run; one error: `termination` at the `while`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_peek(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {  // <- here
    n->value = 0;
  }
}

