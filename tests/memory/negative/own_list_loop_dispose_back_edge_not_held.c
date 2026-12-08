// expect: error termination @ L34
// expect: error permission @ L39
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: 0071 item 8 at a back edge: the body hands the new `n` to `nodes_dispose` (a call whose contract holds a list instance: the loop is a predicate loop for that too), which consumes the list; the invariant's instance is no longer held when the iteration ends: `permission` at the body's closing brace ("... when an iteration ends")
// Pre-registered from record 0071 items 8 and 10, before any run; FIRST-RUN CORRECTION (question 160, the orchestrator's decision): two errors: `permission` at the body's closing brace and `termination` at the loop keyword (the consumed list is no shorter: the implied measure reports it as well; the first draft expected the `permission` only)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void nodes_dispose_consumed(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {  // <- here
    struct node *next = n->next;
    free(n);
    n = next;
    nodes_dispose(n);
  }  // <- here
}

