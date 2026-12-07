// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 1 and 4 (Audit A's SF2, home M8): a `ref_to_uninit` owning member that points to a structure which holds a list (a holder, not a node): refused at the member, naming M8
// Pre-registered from Audit A (build/m4.5f4/s1/auditor-report-A-1.md) and the fixes' reports (il-analyst report 7, edg-backend report 9), before any run on the fixed build; one rejection at the member's line (edg-backend report 9, probe h1.c: `unsupported_annotation` at L5 of the probe)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct holder {
  CERASTES_OWNING CERASTES_REF_TO_UNINIT struct stack *s;  // <- here
};

void f(struct holder *h)
    CERASTES_REQUIRES(cerastes_owns_block(h))
    CERASTES_ENSURES(cerastes_owns_block(h))
{
  (void)h;
}
