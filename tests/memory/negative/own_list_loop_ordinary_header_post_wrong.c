// expect: error postcondition @ L32
// mode: c23, c++20
// twin: tests/memory/own_list_loop_ordinary_header.c
// Pins: 0071 item 11: the same loop with a postcondition that fails for its own reason (`r < k` is false for `k == 0`): one `postcondition` at the `return`, no `permission` or `leak` about the list the loop's frame kept
// Pre-registered from record 0071 item 11, before any run; one error: `postcondition` at the `return`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_count_empty(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r < k)
{
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (s != NULL) {
      total++;
    }
    i++;
  }
  return total;  // <- here
}
