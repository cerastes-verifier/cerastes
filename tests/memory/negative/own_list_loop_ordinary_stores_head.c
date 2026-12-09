// expect: error permission @ L31
// expect: error permission @ L31
// expect: error leak @ L32
// mode: c23, c++20
// twin: tests/memory/own_list_loop_ordinary_loads_head.c
// Pins: 0073 item 13: the loop STORES into the leaf (`s->head = NULL`): the place holds the head node's liveness cell only, not the leaf's cell of the holder nor its instance: one error at the store
// Pre-registered from record 0073 item 13, before any run; one error (UNSURE: the category; `permission` as a store into an unheld cell, but the leaf's cell is held by the frame, not the place, so it may be another row) Corrected after the first run (question 160, 498's precedent for added rows; the reason): the loop's one cause (`s->head = NULL`) is reported as several rows, the first at the use of the head: no row at the store itself (a store into an owning link is allowed), two `permission` at the `return` (the list the `ensures` promises is gone) and one `leak` at the closing brace. S59's single-error twin was a hand-written fixture; the tool's loop place snapshot (il-analyst-l-report-1, fact 1) adds the rows. 
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_clear_heads(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r <= k)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    s->head = NULL;  // <- here
    i++;
  }
  return 0;
}
