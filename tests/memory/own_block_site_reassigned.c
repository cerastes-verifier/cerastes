// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, last bullet (question 1421, the owner's (b)): a parameter that is assigned in the body: the site in the `ensures` is over its value on entry, and the exchange is over that value too
// Pre-registered from record 0071 item 6 (S14 session 2), before this file's first run on a build with the rule; an outcome is a prediction
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void nodes_zero(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n->value = 0;
    n = n->next;
  }
}

void head_set(struct node *h, struct node *m)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h) && m != NULL && cerastes_owns_block(m))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h) && m != NULL && cerastes_owns_block(m))
{
  nodes_zero(h);
  h = m;
  nodes_zero(h);
}
