// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 13 as widened by the owner's answer at session 2's close (question 4; the amended text is record 0073 item 13 as amended in M4.5f5 session 3 and decision 0045's dated note): an ordinary loop nested in another ordinary loop carries the liveness-only place too: the OUTER `while` and the INNER `while` both load `s->head` of a `requires` block site (the shape of the retired pin own_list_loop_ordinary_nested_loads_head.c, which expected `lifetime` at the inner load), the inner snapshot `eb := L` and its amount assigned inside the outer body right before the inner loop, once at each entry: the program verifies
// Pre-registered from record 0073 item 13 as amended for item 3, the owner's question 4 "Build it in session 3" and the retired pin's shape (internal/pending/m4.5f5/s2/probes/nested.c), before any run; verifies in both modes (UNSURE: the one place per loop and the amount the inner snapshot takes: the first run decides). The retired pin is deleted at item 3's commit, this test replaces it, before any run; verifies in both modes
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
    if (s->head == NULL) {
      total++;
    }
    i++;
  }
  return total;
}
