// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 7 (Audit A's SF5 (b)): the value rule's second disjunct as a single-reason must-fail: a fresh node `n` stores a live pointer `m` it does not hold into its owning member: `permission` at the store ("owning field `n->next` receives a pointer that is neither the start of a block the function holds nor a list it holds"); `m` is live (no `lifetime`) and the contract holds no list (no permission atom beside an instance)
// Pre-registered from Audit A (build/m4.5f4/s1/auditor-report-A-1.md) and the fixes' reports (il-analyst report 7, edg-backend report 9), before any run on the fixed build; one error: `permission` at the store (probe v1.c at its L8)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void link_live(struct node *m)
    CERASTES_REQUIRES(cerastes_live(m))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 0;
  n->next = m;  // <- here
  free(n);
}
