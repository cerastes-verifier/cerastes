// expect: error lifetime @ L28
// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/own_walk_second_under_if.c
// Pins: 0077 item 8 (listed limit, a false alarm): a second walk that reuses the cursor, under an `if`: the first list is still lent at `p = h`, because the place rule does not look into an `if`
// Registered from record 0077 and Audit C (S14), before this file's first run
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_find_twice(struct node *h, int more)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *p = h;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    if (p->value == 1) {
      break;
    }
    p = p->next;
  }
  if (more) {
    p = h;  // <- here
    CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))  // <- here2
    while (p != NULL) {
      if (p->value == 2) {
        break;
      }
      p = p->next;
    }
  }
}
