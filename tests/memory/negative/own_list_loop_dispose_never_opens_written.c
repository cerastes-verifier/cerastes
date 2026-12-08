// expect: error termination @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose_written.c
// Pins: 0071 item 10 and S58 (m)'s `s58_m_never_opens_fail.vpr`: the WRITTEN measure and a body that never opens the list: `termination` at the `decreases` clause
// Pre-registered from record 0071 item 10, before any run; one error: `termination` at the `CERASTES_DECREASES` clause
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_spin_written(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))  // <- here
  while (n != NULL) {
    // the body never touches the list
  }
}

