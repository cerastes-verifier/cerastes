// expect: error leak @ L47
// mode: c23, c++20
// twin: tests/memory/own_list_loop_handover_then_return.c
// Pins: 0071 item 8 'Loops' (Audit CL re-read, e4; Audit B's loop note): the `return` out of the loop comes BEFORE the hand-over of a node `m` the iteration allocated: the `return` meets the function's end rows inside the predicate loop with `m`'s block held and nothing handed over: `leak` (the other path hands `m` over and reaches the back edge clean)
// Pre-registered from record 0071 item 8 and own_list_loop_return_open_leak.c (the same row), before any run; one error: `leak` at the function's closing brace (UNSURE: the line, the return or the closing brace; own_list_loop_return_open_leak.c's run put it at the closing brace; and that no second error follows)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void consume(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void f(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = i;
    if (i == 1) {
      return;
    }
    consume(m);
    i++;
  }
}  // <- here
