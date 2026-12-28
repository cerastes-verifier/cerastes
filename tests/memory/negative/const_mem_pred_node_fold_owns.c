// expect: error permission @ L27
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_pred_node.c
// Pins: a `fold` by a function that holds the node under `owns(*n)` only
// Pre-registered from record 0078 item 10 (Part M), before any run: the failing row is the first run's to confirm
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  struct node *next;
  const int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void seal(struct node *n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n))
{
  struct node *tail = NULL;
  CERASTES_FOLD(nodes(tail));
  n->next = tail;
  CERASTES_FOLD(nodes(n));  // <- here
}
