// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/own_list_loop_backedge_two_deep.c
// Pins: 0071 items 8 and 9 at a back edge: without the written `fold` two nodes are open when the iteration ends on the `k != NULL` path: the back edge's fold on demand finds the nested list not held: `permission` at the body's closing brace
// Pre-registered from record 0071 item 8, before any run; one error: `permission` at the body's closing brace
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose_poke(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
    if (n != NULL) {
      struct node *k = n->next;
      if (k != NULL) {
        int v = k->value;
        if (v < 0) {
          abort();
        }
      }
    }
  }  // <- here
}

