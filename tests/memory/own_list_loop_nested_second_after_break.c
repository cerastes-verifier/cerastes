// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 13 as widened (item 3; n5): two inner loops in the outer body, the first left by a `break`: each has its own snapshot assigned right before it, and the `break` leaves the first with its place
// Pre-registered from record 0073 item 13 as amended for item 3 and re-read L-2 (n5), before any run; verifies in both modes (UNSURE: a `break` out of a loop with a place), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_count_nested(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r <= k)
{
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2 && 0 <= i && i < k && 0 <= total && total <= i)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      if (s->head == NULL) {
        break;
      }
      j++;
    }
    int m = 0;
    CERASTES_INVARIANT(0 <= m && m <= 2 && 0 <= i && i < k && 0 <= total && total <= i)
    CERASTES_DECREASES(2 - m)
    while (m < 2) {
      if (s->head == NULL) {
        m++;
      } else {
        m++;
      }
    }
    if (s->head == NULL) {
      total++;
    }
    i++;
  }
  return total;
}
