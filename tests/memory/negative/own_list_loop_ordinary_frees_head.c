// expect: error invalid-free @ L31
// expect: error invalid-free @ L31
// expect: error invalid-free @ L31
// expect: error permission @ L34
// expect: error permission @ L34
// expect: error leak @ L35
// mode: c23, c++20
// twin: tests/memory/own_list_loop_ordinary_loads_head.c
// Pins: 0073 item 13 and S59 (l) `free_head_fail`: the loop frees the head (`free(s->head)`): the place holds the liveness cell only, so the token and the cells `free` asks for are not held: one error at the `free` call (S59: the first block row of the call, the token row)
// Pre-registered from record 0073 item 13, before any run; one error (UNSURE: the category, `invalid-free` or `permission`, as own_tree_free_left_dangling.c and own_list_stack_pop_double_free.c differ) Corrected after the first run (question 160, 498's precedent for added rows; the reason): the loop's one cause (`free(s->head)`) is reported as several rows, the first at the use of the head: three `invalid-free` at the free (not all of it owned, may already be freed, not the start of an allocation), two `permission` at the `return` (the `ensures` list is not owned) and one `leak` at the closing brace. S59's single-error twin was a hand-written fixture; the tool's loop place snapshot (il-analyst-l-report-1, fact 1) adds the rows. 
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_free_heads(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r <= k)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    free(s->head);  // <- here
    i++;
  }
  return 0;
}
