// expect: error leak @ L38
// mode: c23, c++20
// twin: tests/memory/own_walk_same_cursor.c
// Pins: 0077 items 5 and 7, the link row: the passed node no longer points to the next cursor: the second walk with the same cursor passes two nodes in one iteration
// Pre-registered from record 0077 (S14), before any run on a build with kept walks
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_min_max(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *p = h;
  int lo = 0;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    if (p->value < lo) {
      lo = p->value;
    }
    p = p->next;
  }
  p = h;
  int hi = 0;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    if (p->value > hi) {
      hi = p->value;
    }
    p = p->next;
    if (p != NULL) {
      p = p->next;
    }
  }  // <- here
  return lo < hi ? 1 : 0;
}
