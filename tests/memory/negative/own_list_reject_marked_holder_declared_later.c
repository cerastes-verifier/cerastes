// expect: rejected cerastes-unsupported_annotation @ L12
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (Audit A round 3, home M8): a `ref_to_uninit` owning member whose pointee holds a list, with the structure that holds the list declared AFTER it (`struct node;` first): a block site over such a structure is refused at the atom (the member-level check sees the pointee complete only later)
// Pre-registered from edg-backend report 10 and Audit A round 3 (build/m4.5f4/s1/auditor-report-A-3.md), before any run on the fixed build; one rejection at the `requires` atom (probe m9.c: `unsupported_annotation` at its L7, "the block of `head` is a `ref_to_uninit` owning member that points to a structure that holds a list (M8, record 0071 item 4)")
#include <cerastes.h>
#include <stdlib.h>
struct node;
struct stack { CERASTES_OWNING CERASTES_REF_TO_UNINIT struct node *head; };
struct node { struct stack *owner; CERASTES_OWNING struct node *next; int value; };
void f(struct stack *s)
    CERASTES_REQUIRES(s == NULL || cerastes_owns_block(s))  // <- here
{
  if (s != NULL) {
    free(s->head);
    free(s);
  }
}
