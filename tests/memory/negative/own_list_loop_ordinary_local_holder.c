// expect: error lifetime @ L37
// mode: c23, c++20
// twin: tests/memory/own_list_loop_ordinary_loads_head.c
// Pins: 0073 item 13 and 'Not built' (home M8, a listed limit pinned as it behaves): D6 for a holder the function holds otherwise than by a `requires` site (here a stack it allocated itself, with a NON-null head): an ordinary loop loads `s->head`: no liveness-only place is made (the gate wants a plain `requires` site), so the load's `lifetime` row stays: one error at the read
// Written from the auditor's shape (auditor-report-7, lh_nonnull_load.c; settled 2026-12-09 with the advisor, logged in questions.md): the first version of this file (a NULL head, `s->head = NULL` before the loop) VERIFIED, because a null head makes the load's row trivially true: its claim that the limit fires was true of the form, but the program could not show it; a non-null head (a node allocated and stored) does. This is the baseline's path (Commit 2's binary gives the same error), not item 13's
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void local_holder(int k)
    CERASTES_REQUIRES(0 <= k && k <= 100)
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
  m->value = 0;
  s->head = m;
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (s->head == NULL) {  // <- here
      total++;
    }
    i++;
  }
  (void)total;
  free(m);
  free(s);
}
