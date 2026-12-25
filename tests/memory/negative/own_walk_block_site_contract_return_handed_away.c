// expect: error permission @ L34
// mode: c23, c++20
// twin: tests/memory/own_walk_block_site_contract_return.c
// Pins: 0071 item 6, last bullet (question 1421, the owner's (b)): the head's list is disposed before a walk over another list, whose `return` stands in the loop: nothing is held to open at it
// Pre-registered from record 0071 item 6 (S14 session 2), before this file's first run on a build with the rule; an outcome is a prediction
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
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

void nodes_zero_first(struct node *h, struct node *m, int key)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h) && m != NULL && cerastes_owns_block(m))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h) && m != NULL && cerastes_owns_block(m))
{
  nodes_dispose(h);
  struct node *n = m;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL)
  for (;;) {
    if (n->value == key || n->next == NULL) {
      return;
    }
    n = n->next;
  }
}
