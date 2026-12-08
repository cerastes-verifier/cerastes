// expect: rejected cerastes-missing_decreases @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: 0071 item 10 ('A `while` or `for` loop with no `decreases`...'): a `do ... while` loop is not implied a measure (today's `missing_decreases`): a list invariant on a `do ... while (cond)` with no `decreases` is rejected at the `do`
// Pre-registered from record 0071 item 10, before any run; one rejection: `missing_decreases` at the `do` (UNSURE: that `predicate_loop_ok`'s do-while refusal does not also fire)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose_do(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  do {  // <- here
    struct node *next = n->next;
    free(n);
    n = next;
  } while (n != NULL);
}
