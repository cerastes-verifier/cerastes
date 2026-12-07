// expect: error postcondition @ L23
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (the clause after the site): `ensures(cerastes_owns_block(s) && s->head != NULL)` on a function that leaves the stack empty: the `ensures` conjunct `s->head != NULL` is the single `postcondition` (kills the mutant that drops that conjunct)
// Pre-registered from the viper_mutate.py run of the fixed build (report 9, new unkilled groups), before any run; one error: `postcondition` at the closing brace
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void touch_empty(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  (void)s;
}  // <- here
