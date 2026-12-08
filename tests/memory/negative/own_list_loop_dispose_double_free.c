// expect: error invalid-free @ L25
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: 0071 items 6 and 8: `free(n)` twice in the body: after the first free the inserted `unfold`'s guard (cell test and instance test) is false and the block is gone: `invalid-free` at the second `free` (the guard cannot resurrect a freed node)
// Pre-registered from record 0071 item 6, before any run; one error: `invalid-free` at the second `free(n)`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose_twice_free(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    free(n);  // <- here
    n = next;
  }
}

