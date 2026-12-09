// expect: error postcondition @ L43
// mode: c23, c++20
// twin: tests/memory/own_list_loop_outer_place_inner_copy.c
// Pins: 0073 item 13 (D6; the error twin of the carried positive, a weakened postcondition): the same program with `ensures ... r < k`: the head may be NULL at every iteration, so `total` reaches `k` and the strict bound fails at the `return`: one `postcondition`; it shows that the outer loop's place and the inner comparison are checked, not skipped
// Pre-registered from the carried item of the handoff (section 3) and record 0073 item 13; one error at the `return`, before any run
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int f(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r < k)
{
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    struct node *h = s->head;
    int j = 0;
    int seen = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2 && 0 <= seen && seen <= 1 && 0 <= i && i < k && 0 <= total && total <= i)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      if (h == NULL) {
        seen = 1;
      }
      j++;
    }
    if (seen == 1) {
      total++;
    }
    i++;
  }
  return total;  // <- here
}
