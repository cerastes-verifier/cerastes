// expect: rejected cerastes-unsupported_annotation @ L27
// mode: c23, c++20
// twin: tests/memory/own_nodes_cycle_pair.c
// Pins: 0073 item 1 and "Not built" (home M8: a marked owning member of a node, here of a structure whose pointee reaches a mutual cycle), order 1: the marked member `w` of `H` points to a holder `W` whose link reaches the cycle `A`/`B`; `H` is declared last: a `ref_to_uninit` owning member over a mutual owning cycle is refused AT THE MEMBER, `unsupported_annotation` (the audit found the refusal reached only by the atom-level backstop in two of the three declaration orders; the edg-backend makes all three refuse at the member: own_list_reject_marked_leaf.c is the list's, own_tree_reject_marked_link.c the tree's)
// Pre-registered from Audit C (build/m4.5f5/s3/auditor-report-3.md, issue 2; probe q1_marked1.c in /tmp/claude-1000/s/204128943183/scratchpad/audit-c/), before any run in the suite; one rejection at the marked member (UNSURE: the audit's c3 binary reached this order only at the atom backstop; the edg-backend's fix moves it to the member, which is what is registered)
#include <cerastes.h>
#include <stdlib.h>

struct H;
struct B;

struct A {
  struct H *h;
  CERASTES_OWNING struct B *b;
};

struct B {
  CERASTES_OWNING struct A *a;
  int v;
};

struct W {
  CERASTES_OWNING struct A *head;
};

struct H {
  CERASTES_OWNING CERASTES_REF_TO_UNINIT struct W *w;  // <- here
  int k;
};

void f(struct H *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
{
  if (h != NULL) {
    free(h->w);
    free(h);
  }
}
