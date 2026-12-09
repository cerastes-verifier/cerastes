// expect: error lifetime @ L31
// mode: c23, c++20
// twin: tests/memory/own_list_loop_ordinary_nested_outer_keeps_place.c
// Pins: 0073 item 13 (D6) and Audit LL (a listed limit, home M8, fail closed): a NESTED ordinary loop: an outer and an inner `while` both load `s->head` of a `requires` block site. The liveness-only place is made for a loop that is not nested in another loop only (the nested form was unaudited and the lint refuses its Viper), so the inner loop keeps Commit 2's behaviour: `lifetime` at the inner load. One error at the inner load
// Pre-registered from Audit LL's probe (w/c/nested.c; Commit 2's binary reported `lifetime` at BOTH loads; with the gate the outer loop has its place, so only the inner load is expected), before the run; UNSURE until the run: the line is the inner load, and no second error. Its twin is the positive own_list_loop_ordinary_nested_outer_keeps_place.c (the outer loop alone keeps its place: verified); the plain positive loads_head.c is the twin of the other negatives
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
      if (s->head == NULL) {  // <- here
      }
      j++;
    }
    if (s->head == NULL) {
      total++;
    }
    i++;
  }
  return total;
}
