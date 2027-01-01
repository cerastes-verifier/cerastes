#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct item {
  CERASTES_OWNING struct item *next;
  int value;
};

struct node {
  CERASTES_OWNING struct node *next;
  CERASTES_OWNING struct item *items;
};

int nodes_count_items(struct node *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, (t == NULL || cerastes_owns_block(t)) && 0 <= r)
{
  int k = 0;
  CERASTES_INVARIANT((t == NULL || cerastes_owns_block(t)) && 0 <= k && k <= 1000)
  while (t != NULL) {
    struct item *u = t->items;
    CERASTES_INVARIANT((u == NULL || cerastes_owns_block(u)) && 0 <= k && k <= 1000)
    while (u != NULL) {
      if (k < 1000) {
        k++;
      }
      u = u->next;
    }
    t->items = NULL;
    t = t->next;
  }
  return k;
}

int main(void)
{
  struct node *t = NULL;
  return nodes_count_items(t);
}
