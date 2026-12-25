// expect: rejected cerastes-unsupported_statement @ L20
// mode: c23, c++20
// twin: tests/memory/own_walk_cond_next.c
// Pins: 0077 items 1 and 10: a function with a `goto` has no kept walk, so the cursor dereferenced in the loop's condition is refused, as before Part C
// Registered from record 0077 and Audit C (S14), before this file's first run
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_last_goto(struct node *h, int k)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES((h == NULL || cerastes_owns_block(h)))
{
  struct node *c = h;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  while (c->next != NULL) {  // <- here
    c = c->next;
  }
  if (k) {
    goto out;
  }
  k = 1;
out:
  return;
}
