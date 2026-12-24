// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18 and question 1207: a `switch` in a loop over a node that is open before the loop and that the invariant does not hold: nothing is opened inside the loop (the loop would otherwise become a predicate loop and be refused)
// The planning's loop_switch.c: verifies before S13 and stays verified
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int count_one(int k)
    CERASTES_REQUIRES(0 <= k)
    CERASTES_ENSURES(r, 0 <= r)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 1;
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= c && c <= 1)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    switch (n->value) {
      case 1:
        c = 1;
        break;
      default:
        c = 0;
        break;
    }
    i = i + 1;
  }
  free(n);
  return c;
}
