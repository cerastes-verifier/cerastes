// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/own_walk_return_before_place.c
// Pins: 0077 item 7: the cursor's node is freed before a `return` that stands before the give-back place: the give-back before the `return` (Audit C: without that give-back the category and line are the same, the function end's `permission`, so this file does not tell the two apart: own_walk_block_freed.c does, and own_walk_return_before_place.c fails without it)
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; item 7: the rows stand at the statement the give-back stands behind (a loop: its closing brace), at a jump at the jump
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_append_if(struct node *n, struct node *m)
    CERASTES_REQUIRES(n != NULL && (n == NULL || cerastes_owns_block(n)) && (m == NULL || cerastes_owns_block(m)))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *c = n;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  for (;;) {
    struct node *next = c->next;
    if (next == NULL) {
      break;
    }
    c = next;
  }
  if (m == NULL) {
    free(c);
    return;  // <- here
  }
  c->next = m;
}
