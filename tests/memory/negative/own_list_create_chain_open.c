// expect: error permission @ L38
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 8 and the listed limit (more than one node open at a hand-over): a two-node chain returned inside the stack, the second node a plain block: the fold on demand folds one node deep, the nested held row of the first node is the single `permission` at the `return` ("write `CERASTES_FOLD` for the nodes beyond")
// Pre-registered from Audit A (build/m4.5f4/s1/auditor-report-A-1.md) and the fixes' reports (il-analyst report 7, edg-backend report 9), before any run on the fixed build; report 8's family B; one error: `permission` at the `return`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *make_two(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r))
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = NULL;
  m->value = 2;
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = m;
  n->value = 1;
  s->head = n;
  return s;  // <- here
}
