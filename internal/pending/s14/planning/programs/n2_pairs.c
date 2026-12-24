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
  while (a != NULL) {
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
