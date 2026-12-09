// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 13 (D6) and Audit LL's nested gate: the OUTER loop loads `s->head` of a `requires` block site and keeps its liveness-only place; the INNER loop is nested and only counts (it loads nothing): the program verifies. Since item 3 (record 0073 item 13 as amended in M4.5f5 session 3) an inner loop that loads `s->head` gets a place too (own_list_loop_nested_loads_head.c); this program stays as the shape whose inner loop carries no place
// Written from the re-read L-2's probe n11_inner_no_load.c (auditor-report-9, note 7; verified on b4L); its twin is own_list_loop_ordinary_nested_outer_keeps_place_post.c (the weakened postcondition `r < k`: one `postcondition` at the `return`)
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
      j++;
    }
    if (s->head == NULL) {
      total++;
    }
    i++;
  }
  return total;
}
