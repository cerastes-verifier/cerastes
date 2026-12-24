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
    dispose_ref(&b->next->bag);
  }
}
int main(void)
{
  return 0;
}
