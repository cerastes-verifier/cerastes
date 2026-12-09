// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 10 for a list node (a recursion over a list, the measure IMPLIED): `nodes_dispose_rec(next)` after `free(n)` hands over the list `n->next` owns, held since the inserted `unfold`; the nested fact meets Silicon's check
// Pre-registered from record 0073 item 10, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_dispose_rec(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  if (n == NULL) {
    return;
  }
  struct node *next = n->next;
  free(n);
  nodes_dispose_rec(next);
}
