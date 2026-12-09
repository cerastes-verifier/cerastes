// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 13 as widened (item 3; the audit's n8): only the INNER loop loads `s->head`, the outer loop does not: it verifies, because the enclosing ordinary loop carries the place too (it reads `s->head` through its inner loop), so the inner snapshot takes the amount the outer place holds. EVIDENCE, not a first-run correction: the il-analyst's scratch build verifies this shape in Silicon (VIR self-test case partl13_nested_only_the_inner_loop_loads); an earlier registration of this file expected `lifetime` at the inner load, from the amendment's added sentence for a loop that frames nothing
// Pre-registered from record 0073 item 13 as amended for item 3 and the il-analyst's self-test case partl13_nested_only_the_inner_loop_loads (scratch build evidence), before any run; verifies in both modes, before any run; verifies in both modes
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
        j++;
      } else {
        j++;
      }
    }
    i++;
  }
  return total;
}
