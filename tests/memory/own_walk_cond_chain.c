// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 10 with 0073 item 18: a chain that starts at the cursor in a kept walk's condition (`c->next->value`): the search of a sorted insert
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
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
  while (c->next != NULL && c->next->value < x) {
    c = c->next;
  }
  m->next = c->next;
  c->next = m;
}
