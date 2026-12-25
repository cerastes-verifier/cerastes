// expect: verified
// mode: c23
// Probe: two moves ahead and back through v = x; opens the node below the next one
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};


void f(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *p = h;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    struct node *x = p->next;
    if (x != NULL) {
      p = x;
      if (p->next != NULL) {
        p = p->next;
        int y = p->value;
        p = x;
      }
    } else {
      p = x;
    }
  }
}
