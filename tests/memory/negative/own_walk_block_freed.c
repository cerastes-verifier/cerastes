// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/own_walk_block.c
// Pins: 0077 item 7: the cursor's node is freed in a later `if`: the give-back stands behind that `if`, so its rows are reported at the `if`
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; item 7: the rows stand at the statement the give-back stands behind (a loop: its closing brace)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_mark(struct node *h, int walk, int stop)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *c = h;
  if (walk) {
    CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
    for (;;) {
      struct node *next = c->next;
      if (next == NULL) {
        break;
      }
      c = next;
    }
  }
  if (stop) {
    return;
  }
  if (walk) {  // <- here
    free(c);
  }
}
