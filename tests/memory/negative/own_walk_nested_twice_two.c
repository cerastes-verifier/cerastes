// expect: error leak @ L37
// mode: c23, c++20
// twin: tests/memory/own_walk_nested_twice.c
// Pins: 0077 items 5 and 9, the link row: the passed node no longer points to the next cursor: a walk two loops deep passes two nodes in one iteration
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; first-run correction (question 160): the program carries its positive's corrected inner invariant
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_rounds(struct node *h, int k)
    CERASTES_REQUIRES((h == NULL || cerastes_owns_block(h)) && 0 <= k && k <= 3)
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  int total = 0;
  int i = 0;
  CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= i && i <= k && 0 <= total && total <= 100)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    int j = 0;
    CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= j && j <= k && 0 <= total && total <= 100)
    CERASTES_DECREASES(k - j)
    while (j < k) {
      struct node *n = h;
      CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= total && total <= 100)
      while (n != NULL) {
        if (n->value == j && total < 100) {
          total++;
        }
        n = n->next;
        if (n != NULL) {
          n = n->next;
        }
      }  // <- here
      j++;
    }
    i++;
  }
  return total;
}
