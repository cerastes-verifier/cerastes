// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17 at a `return` inside a loop (and at its back edge): two nodes are open when the function returns from the body
// Pre-registered from record 0073 item 17 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int second_matches(struct node *n, int key, int rounds)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= rounds)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int i = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(0 <= i && i <= rounds)
  CERASTES_DECREASES(rounds - i)
  while (i < rounds) {
    if (n != NULL) {
      struct node *m = n->next;
      if (m != NULL) {
        if (m->value == key) {
          return 1;
        }
      }
    }
    i++;
  }
  return 0;
}
