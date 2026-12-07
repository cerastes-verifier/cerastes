// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 listed limit (Audit A's N1): the `requires` form of a contract read below the first node: `s->head->value == 5` in a `requires` reads a cell inside the list instance, which the clause list holds as an instance: `permission` at the clause (the read is lowered as the default value, so the clause is vacuous for the callee, but the error stands and nothing verifies)
// Pre-registered from Audit A (build/m4.5f4/s1/auditor-report-A-1.md) and the fixes' reports (il-analyst report 7, edg-backend report 9), before any run on the fixed build; one error: `permission` at the `requires` clause; UNSURE whether a second error (the function's return rows under the lowered clause) is also reported
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void peek(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL && s->head->value == 5)  // <- here
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  (void)s;
}
