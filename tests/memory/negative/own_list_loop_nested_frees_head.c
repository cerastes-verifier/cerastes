// expect: error lifetime @ L40
// expect: error invalid-free @ L37
// expect: error invalid-free @ L37
// expect: error invalid-free @ L37
// expect: error permission @ L45
// expect: error permission @ L45
// expect: error leak @ L46
// mode: c23, c++20
// twin: tests/memory/own_list_loop_nested_loads_head.c
// Pins: 0073 item 13 as widened (item 3): the INNER loop frees the head (`free(s->head)`): the nested place holds the liveness cell only, so the token and the cells `free` asks for are not held: the rows of the single-loop twin own_list_loop_ordinary_frees_head.c (three `invalid-free` at the `free`, two `permission` at the `return`, one `leak` at the closing brace), one cause
// Pre-registered from record 0073 item 13 as amended for item 3 and own_list_loop_ordinary_frees_head.c, before any run; the rows are copied from that twin (UNSURE: the nested wrapper may add rows at the inner or outer loop's invariants; the audit's mixed shape m1 reported 7 rows on the unwidened binary) . CORRECTED after the first run (question 160, classification (a), a prediction error in the row count): the outer loop's own load `if (s->head == NULL)` (after the inner loop frees the head) is a second `lifetime` row, `uses s->head after the object it points to may have ended`: the single-loop twin has no such load (its loop does not load the head, so it has no place); a probe of this shape without that outer load gives exactly the registered rows (permission x2 and leak, the item-3 build), so the extra row is one consequence of the one cause (the head lost in the inner loop), reported at the outer load; all line numbers below are one more than in the first registration (the new expect line)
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
      free(s->head);  // <- here
      j++;
    }
    if (s->head == NULL) {
      total++;
    }
    i++;
  }
  return total;  // <- here
}  // <- here
