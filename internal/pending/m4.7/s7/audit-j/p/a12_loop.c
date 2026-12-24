#include "j.h"
struct bn {
  CERASTES_OWNING struct bn *next;
  struct node *bag;
};
void z(struct bn *b)
    CERASTES_REQUIRES(b == NULL || cerastes_owns_block(b))
    CERASTES_ENSURES(b == NULL || cerastes_owns_block(b))
{
  if (b != NULL && b->next != NULL) {
    struct bn *m = b->next;
    m->bag = NULL;
    struct node *q = m->bag;
    CERASTES_FOLD(nodes(q));
    push(&m->bag, 1);
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      push(&m->bag, i);
      ++i;
    }
    dispose_ref(&m->bag);
  }
}
int main(void)
{
  return 0;
}
