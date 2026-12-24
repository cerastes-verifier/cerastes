#include "j.h"
struct bn {
  CERASTES_OWNING struct bn *next;
  struct node *bag;
};
void touch(struct bn *b)
    CERASTES_REQUIRES(b == NULL || cerastes_owns_block(b))
    CERASTES_ENSURES(b == NULL || cerastes_owns_block(b))
{
  if (b != NULL && b->next != NULL) {
    b->next->bag = NULL;
  }
}
void fill(struct node **n, int k)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < 100 && 0 <= k && k <= 10)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + k)
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*n) && nodes(*n) && 0 <= i && i <= k && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    push(n, i);
    ++i;
  }
}
void z(struct bn *b, int k)
    CERASTES_REQUIRES((b == NULL || cerastes_owns_block(b)) && 0 <= k && k <= 10)
    CERASTES_ENSURES(b == NULL || cerastes_owns_block(b))
{
  if (b != NULL && b->next != NULL && b->next->next != NULL) {
    struct bn *m = b->next->next;
    m->bag = NULL;
    struct node *q = m->bag;
    CERASTES_FOLD(nodes(q));
    fill(&m->bag, k);
    struct node *keep = m->bag;
    int c = 0;
    CERASTES_INVARIANT((b == NULL || cerastes_owns_block(b)) && 0 <= c && c <= 3)
    CERASTES_DECREASES(3 - c)
    while (c < 3) {
      if (b != NULL && b->next != NULL) {
        b->next->bag = NULL;
      }
      ++c;
    }
    CERASTES_CHECK(nodes_count(keep) == k);
    nodes_dispose(keep);
  }
}
int main(void)
{
  return 0;
}
