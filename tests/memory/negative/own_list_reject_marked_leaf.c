// expect: rejected cerastes-unsupported_annotation @ L15
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 1 and 4 (Audit A's SF2, home M8): a `ref_to_uninit` owning member whose pointee is a list node: refused at the member, naming M8 (it was covered by any source, with no instance, before the fix)
// Pre-registered from Audit A (build/m4.5f4/s1/auditor-report-A-1.md) and the fixes' reports (il-analyst report 7, edg-backend report 9), before any run on the fixed build; one rejection at the member's line (edg-backend report 9: `unsupported_annotation` at the marker, probes m1.c, m2.c)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING CERASTES_REF_TO_UNINIT struct node *head;  // <- here
};

void f(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  (void)s;
}
