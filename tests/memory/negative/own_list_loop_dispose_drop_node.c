// expect: error leak @ L25
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: 0071 items 8 and 12 at a back edge (record 0070 item 11's token row, as pred_loop_dispose_drop_node.c): the body opens `n` (inserted `unfold`) and advances without `free(n)`: the node's block token and cells are held at the back edge and no instance covers them: `leak` at the body's closing brace
// Pre-registered from record 0071 item 12, before any run; one error: `leak` at the body's closing brace (UNSURE: that no second error follows: the instance rows hold, the measure decreases)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose_drop(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    n = next;
  }  // <- here
}

