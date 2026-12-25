// expect: error null-dereference @ L25
// mode: c23, c++20
// twin: tests/memory/own_walk_cond_chain.c
// Pins: 0077 item 10: the chain's link may be null: the condition reads through it without a test
// Pre-registered from record 0077 item 10 (S14), before any run on a build with the dereference in a condition
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_insert_after(struct node *h, int x)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->value = x;
  struct node *c = h;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  while (c->next->value < x) {  // <- here
    c = c->next;
  }
  m->next = c->next;
  c->next = m;
}
