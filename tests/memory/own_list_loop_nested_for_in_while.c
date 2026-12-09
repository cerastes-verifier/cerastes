// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 13 as widened (item 3; the audit's n1): an inner `for (; j < 2; j++)` in an outer `while`, both loading `s->head`: the same place as the while-in-while shape
// Pre-registered from record 0073 item 13 as amended for item 3 and re-read L-2's shape list (auditor-report-9, n1), before any run; verifies in both modes (UNSURE: the loop `for` with its own `j` update), before any run; verifies in both modes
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
    for (; j < 2; j++) {
      if (s->head == NULL) {
        total += 0;
      }
    }
    if (s->head == NULL) {
      total++;
    }
    i++;
  }
  return total;
}
