// expect: error termination @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: 0071 item 10 and S58 (m)'s `s58_m_never_opens_fail.vpr`: an IMPLIED measure and a body that never opens the list (it reads nothing of it and leaves `n`): no nested fact, `decreases P(n)` is not met: `termination` at the loop keyword ("the list `n` owns may not get shorter in this loop")
// Pre-registered from record 0071 item 10, before any run; one error: `termination` at the `while` (the keyword: the measure is implied, so there is no clause)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_spin(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {  // <- here
    // the body never touches the list
  }
}

