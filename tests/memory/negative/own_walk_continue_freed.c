// expect: error permission @ L37
// mode: c23, c++20
// twin: tests/memory/own_walk_nested_continue.c
// Pins: 0077 item 7: the cursor's node is freed before a `continue` of the enclosing loop that stands before the give-back place
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; item 7: the rows of a give-back before a jump are reported at the jump
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_stamp_odd(struct node *h, int k)
    CERASTES_REQUIRES((h == NULL || cerastes_owns_block(h)) && 0 <= k && k <= 10)
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  int i = 0;
  CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
    struct node *c = h;
    if (c == NULL) {
      continue;
    }
    CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
    for (;;) {
      struct node *next = c->next;
      if (next == NULL) {
        break;
      }
      c = next;
    }
    if (i == 3) {
      free(c);
      continue;  // <- here
    }
    c->value = i;
  }
}
