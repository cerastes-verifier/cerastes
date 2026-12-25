// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 8 and 0071 item 6, last bullet: the contract written as the list (`h != NULL && (h == NULL || cerastes_owns_block(h))`), which the give-back satisfies
// twin-exempt: the walk with the head handed over is own_walk_block_site_contract.c (the block-site form), whose must-fail tests are negative/own_walk_block_site_contract_*.c
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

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
}
