#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct node *add(struct node *h, int key)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct node *p = h;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL && p->value != key) {
    p = p->next;
  }
  bool found = p != NULL;
  if (!found) {
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = h;
    m->value = key;
    return m;
  }
  return h;
}
