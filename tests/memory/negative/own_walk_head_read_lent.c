// expect: error lifetime @ L25
// mode: c23, c++20
// twin: tests/memory/own_walk_head_read_after.c
// Pins: 0077 item 8 (listed limit): the cursor is used after the read, so the list is still lent where the head is read through the copy `h`
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; first-run correction (question 160): item 8: the lent head is already read by the test `h != NULL`, so the `lifetime` stands at the `if`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_first_or_last(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *h = n;
  int last = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    last = n->value;
    n = n->next;
  }
  if (h != NULL) {  // <- here
    last = h->value;
  }
  CERASTES_CHECK(n == NULL);
  return last;
}
