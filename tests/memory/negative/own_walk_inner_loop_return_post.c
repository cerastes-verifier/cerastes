// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/own_walk_return_inner_loop.c
// Pins: 0077 item 5: the `ensures` is checked at a `return` in an ordinary loop inside a walk, after the walk's step in the landing
// Pre-registered from record 0077 (S14), before any run on a build with kept walks
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

bool nodes_any_below(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 10)
    CERASTES_ENSURES(r, (n == NULL || cerastes_owns_block(n)) && !r)
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    int v = n->value;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= k)
    CERASTES_DECREASES(k - i)
    while (i < k) {
      if (v == i) {
        return true;  // <- here
      }
      i++;
    }
    n = n->next;
  }
  return false;
}
