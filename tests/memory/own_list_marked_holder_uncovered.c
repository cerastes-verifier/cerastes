// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071's new listed limit (home M8, Audit A round 3): a `ref_to_uninit` owning member that points to a list holder declared later, never covered by a site, is accepted: the function allocates the stack and a node, stores the node, frees the head and the stack; the leak row still catches a node left behind (the twin)
// Pre-registered from edg-backend report 10 and Audit A round 3 (build/m4.5f4/s1/auditor-report-A-3.md), before any run on the fixed build; verifies in both modes (probe w0.c); UNSURE: native-ok (the `ref_to_uninit` macro compiles natively)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct node;
struct stack { CERASTES_OWNING CERASTES_REF_TO_UNINIT struct node *head; };
struct node { struct stack *owner; CERASTES_OWNING struct node *next; int value; };
void w0(void)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) { abort(); }
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  n->owner = s; n->next = NULL; n->value = 0;
  s->head = n;
  free(s->head);
  free(s);
}
