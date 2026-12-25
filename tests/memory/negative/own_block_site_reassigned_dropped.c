// expect: error permission @ L44
// mode: c23, c++20
// twin: tests/memory/own_block_site_reassigned.c
// Pins: 0071 item 6, last bullet (question 1421, the owner's (b)): the list the parameter held on entry is disposed and the parameter then names another list: the site is over the entry value, so the other list does not satisfy it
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
  nodes_dispose(h);
  h = m;
  nodes_zero(h);
}
