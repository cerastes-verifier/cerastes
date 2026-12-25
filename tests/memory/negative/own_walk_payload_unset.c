// expect: error leak @ L32
// mode: c23, c++20
// twin: tests/memory/own_walk_payload_set.c
// Pins: 0077 item 5 (cold read, finding 6): a record without a written value stored into a passed node's payload: the node cannot be closed
// Pre-registered from record 0077 (S14), before any run on a build with kept walks
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int x;
};

struct node {
  CERASTES_OWNING struct node *next;
  CERASTES_OWNING struct record *rec;
};

void nodes_fill(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    if (n->rec == NULL) {
      struct record *r = (struct record *)malloc(sizeof(struct record));
      if (r == NULL) {
        abort();
      }
      n->rec = r;
    }
    n = n->next;
  }  // <- here
}
