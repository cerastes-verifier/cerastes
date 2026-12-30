// expect: error permission @ L38
// mode: c23, c++20
// twin: tests/memory/own_walk_block_site_contract_list.c
// Pins: 0077 item 8 and 0071 item 6, last bullet: under the contract written as the list, the walk whose head is handed
// over and disposed gives nothing back: the postcondition has no block to take
// Pre-registered before any run (M4.8 session 1, pairs): `permission` at the closing brace of `nodes_zero_from`, as for the
// block-site form (own_walk_block_site_contract_handed_away.c)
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

void nodes_zero_from(struct node *h)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(h != NULL && (h == NULL || cerastes_owns_block(h)))
{
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n->value = 0;
    n = n->next;
  }
  nodes_dispose(h);
}
