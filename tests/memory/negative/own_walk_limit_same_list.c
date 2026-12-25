// expect: error termination @ L20
// mode: c23, c++20
// twin: tests/memory/own_walk_nested.c
// Pins: 0077 'Not built' (1410): a walk inside a walk of the same structure: the size fact does not survive the inner give-back, so the outer measure fails
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; measured in the planning spike n2_pairs
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

bool nodes_has_duplicate(struct node *a)
    CERASTES_REQUIRES(a == NULL || cerastes_owns_block(a))
    CERASTES_ENSURES(a == NULL || cerastes_owns_block(a))
{
  bool dup = false;
  CERASTES_INVARIANT(a == NULL || cerastes_owns_block(a))
  while (a != NULL) {  // <- here
    int av = a->value;
    struct node *b = a->next;
    CERASTES_INVARIANT(b == NULL || cerastes_owns_block(b))
    while (b != NULL) {
      if (b->value == av) {
        dup = true;
      }
      b = b->next;
    }
    a = a->next;
  }
  return dup;
}
