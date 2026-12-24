// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/own_via_after_free.c
// Pins: the chain goes through a link to a freed node: no node is opened and the read reports `permission`
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int drop_second(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct node *m = n->next;
  if (m != NULL && m->next == NULL) {
    free(m);
    int v = n->next->value;  // <- here
    n->next = NULL;
    return v;
  }
  return 0;
}
