// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 13 as widened (item 3; n7): an outer `do ... while (i < k)` (with `1 <= k`) and an inner `while`, both loading `s->head`
// Pre-registered from record 0073 item 13 as amended for item 3 and re-read L-2 (n7), before any run; verifies in both modes (UNSURE: the place of a do-while loop and the back edge's not-lost row), before any run; verifies in both modes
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
    CERASTES_REQUIRES(cerastes_owns_block(s) && 1 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r <= k)
{
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i < k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  do {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2 && 0 <= i && i < k && 0 <= total && total <= i)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      if (s->head == NULL) {
        j++;
      } else {
        j++;
      }
    }
    if (s->head == NULL) {
      total++;
    }
    i++;
  } while (i < k);
  return total;
}
