// expect: verified
// expect: native-ok
// c-only: C++ on the heap stays refused (record 0078 item 10)
// Pins: C: a predicate node with a `const` member: the node is folded, unfolded and freed
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in C
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  struct node *next;
  const int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void build(void)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  struct node *tail = NULL;
  CERASTES_FOLD(nodes(tail));
  n->next = tail;
  *(int *)&n->value = 5;
  CERASTES_FOLD(nodes(n));
  CERASTES_UNFOLD(nodes(n));
  int v = n->value;
  CERASTES_CHECK(v == 5);
  (void)v;
  CERASTES_UNFOLD(nodes(tail));
  free(n);  // end
}
