// expect: error leak @ L31
// mode: c23, c++20
// twin: tests/memory/own_list_loop_backedge_open.c
// Pins: 0071 items 8 and 12 at a back edge: the new `n` opened by the `if` also gets `n->next = NULL`: the list its `next` owned is held at the back edge and is not the loop's instance: `leak` at the body's closing brace (the control own_list_loop_backedge_open.c only reads)
// Pre-registered from record 0071 items 8 and 12, before any run; one error: `leak` at the body's closing brace (UNSURE: that the termination plugin adds nothing: the write is before the refold, the limit own_list_limit_loop_write_refold.c)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int nodes_last_value(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  int last = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
    if (n != NULL) {
      last = n->value;
      n->next = NULL;
    }
  }  // <- here
  return last;
}

