// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 13 as widened (item 3; n10): the outer `for` loads `s->head` in its condition (`i < k && s->head == NULL`), the inner loop loads it too: the outer place covers the condition's load, the inner place is assigned in the body
// Pre-registered from record 0073 item 13 as amended for item 3 and re-read L-2 (n10), before any run; verifies in both modes (UNSURE: the load in the `for` condition; the audit's n10b form `s->head != NULL` after `&&` did not verify on either binary), before any run; verifies in both modes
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
  for (; i < k && s->head == NULL; i++) {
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
    total++;
  }
  return total;
}
