// expect: error leak @ L26
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: 0071 'Listed limits' (a magic wand: S14, needs segments): a loop that walks a list and keeps it: `last = n->value; n = n->next;` opens each node and moves on; the opened node's cells and token are held at the back edge and no instance covers them: `leak` at the body's closing brace
// Pre-registered from record 0071 'Listed limits' and item 12, before any run; one error: `leak` at the body's closing brace (the fail-closed outcome of a walk that keeps its list)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int nodes_last(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  int last = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    last = n->value;
    n = n->next;
  }  // <- here
  return last;
}

