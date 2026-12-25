#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
void insert_sorted_after(struct node *h, int key)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *p = h;
  CERASTES_INVARIANT((p == NULL || cerastes_owns_block(p)) && p != NULL)
  while (p->next != NULL && p->next->value < key) {
    p = p->next;
  }
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->value = key;
  m->next = p->next;
  p->next = m;
}
