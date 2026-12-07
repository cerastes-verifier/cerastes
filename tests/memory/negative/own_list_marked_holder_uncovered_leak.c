// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/own_list_marked_holder_uncovered.c
// Pins: 0071's new listed limit (home M8, Audit A round 3): the same program without `free(s->head)`: the node the marked member points to is still owned at the return, so the leak row reports it
// Pre-registered from edg-backend report 10 and Audit A round 3 (build/m4.5f4/s1/auditor-report-A-3.md), before any run on the fixed build; one error: `leak` at the closing brace (probe w1.c, leak at its L16)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct node;
struct stack { CERASTES_OWNING CERASTES_REF_TO_UNINIT struct node *head; };
struct node { struct stack *owner; CERASTES_OWNING struct node *next; int value; };
void w1(void)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) { abort(); }
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  n->owner = s; n->next = NULL; n->value = 0;
  s->head = n;
  free(s);
}  // <- here
