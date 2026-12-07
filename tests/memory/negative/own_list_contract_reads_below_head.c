// expect: error permission @ L21
// expect: error postcondition @ L30
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 and the plan's section 1 (listed limits): `s->head->value` in an `ensures` reads a cell inside the list instance, which the clause list holds as an instance, not as cells: the ordinary `permission` error at the clause, and the postcondition is then unprovable (`postcondition` at the closing brace)
// Pre-registered from record 0071 item 4 and the plan's section 1 (listed limits, pinned as the code behaves), before any run; one error: `permission` at the `ensures` clause that reads `*s->head` (0037 items 7, 8 and 10: a contract clause reads `*p` without an earlier `owns`/`reads` of it); UNSURE whether the driver also reports it at the callee's head or the clause only First-run correction (question 160): the build reports BOTH the `permission` at the clause (L20, as registered; it matched in the first run, which prints only extra errors) and a `postcondition` at the closing brace of `stack_push` (the read is unprovable at the end: the same cause); an earlier report 6 misread the run as a replacement. The expect lines moved by one for the added line.
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL && s->head->value == value)  // <- here
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->value = value;
  s->head = n;
}
