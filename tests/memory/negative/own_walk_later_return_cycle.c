// expect: error permission @ L36
// mode: c23, c++20
// twin: tests/memory/own_walk_break_later_loop.c
// Pins: 0077 item 7: the cursor's node links to itself where a `return` in a later loop stands before the give-back place (the link is mended behind the loop)
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; item 7: the rows of a give-back before a jump are reported at the jump
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_mark_last(struct node *h, int k)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)) && 0 <= k && k <= 10)
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *c = h;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  for (;;) {
    struct node *next = c->next;
    if (next == NULL) {
      break;
    }
    c = next;
  }
  c->next = c;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (i == 3) {
      break;
    }
    if (i == 5) {
      return;  // <- here
    }
    i++;
  }
  c->next = NULL;
  c->value = i;
}
