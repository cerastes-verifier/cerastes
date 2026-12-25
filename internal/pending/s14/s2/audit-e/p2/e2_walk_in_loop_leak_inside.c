#include <cerastes.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_drop(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
{
  CERASTES_INVARIANT(h == NULL || cerastes_owns_block(h))
  while (h != NULL) {
    struct node *next = h->next;
    free(h);
    h = next;
  }
}

struct node *nodes_make(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  return NULL;
}

void f(struct node *h, int k)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h) && 0 <= k && k <= 10)
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  CERASTES_FOLD(cerastes_owns_block(h));
  CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= k && k <= 10)
  CERASTES_DECREASES(k)
  while (k > 0) {
    struct node *n = h;
    CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
    while (n != NULL) {
      if (n->value == k) {
        struct node *x = malloc(sizeof *x);
        if (x == NULL) {
          abort();
        }
        x->next = NULL;
        x->value = 0;
        CERASTES_FOLD(cerastes_owns_block(x));
        return;
      }
      n = n->next;
    }
    k--;
  }
}
