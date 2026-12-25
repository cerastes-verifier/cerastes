// expect: error leak @ L37
// mode: c23, c++20
// twin: tests/memory/own_walk_nested.c
// Pins: 0077 item 6 (cold read, finding 3): a walk inside a loop whose list the function neither hands back nor disposes: ONE error, the ordinary row at the function's end
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; first-run correction (question 160): the ordinary leak row of the function's end stands at the closing brace
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_hits(struct node *h, int k)
    CERASTES_REQUIRES((h == NULL || cerastes_owns_block(h)) && 0 <= k && k <= 10)
{
  int total = 0;
  int i = 0;
  CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    bool hit = false;
    struct node *n = h;
    CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
    while (n != NULL) {
      if (n->value == i) {
        hit = true;
      }
      n = n->next;
    }
    if (hit) {
      total++;
    }
    i++;
  }
  return total;
}  // <- here
