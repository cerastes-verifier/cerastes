// expect: rejected cerastes-unsupported_annotation @ L14
// expect: rejected cerastes-unsupported_annotation @ L15
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (Audit A round 3, home M8): the `cerastes_owns(s->head)` cover of a `ref_to_uninit` owning member that points to a list holder declared later: refused at the atom, as the block site over the structure is
// Pre-registered from edg-backend report 10 and Audit A round 3 (build/m4.5f4/s1/auditor-report-A-3.md), before any run on the fixed build; one rejection per clause that holds the cover (the `requires` L8 and the `ensures` L9 of probe c2.c), as own_list_reject_marker_with_site.c reports each atom; UNSURE: whether the `ensures` atom is reported too
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct node;
struct stack { CERASTES_OWNING CERASTES_REF_TO_UNINIT struct node *head; };
struct node { struct stack *owner; CERASTES_OWNING struct node *next; int value; };
void c2(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(s->head))  // <- here
    CERASTES_ENSURES(cerastes_owns(s->head))  // <- here
{
}
