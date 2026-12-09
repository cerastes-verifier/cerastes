// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_nodes_cycle_pair.c
// Pins: 0073 item 1 and "Not built" (home M8: a marked owning member of a node, here of a structure whose pointee reaches a mutual cycle), order 3: the marked member `head` of `S` points to the cycle member `A`, and `S` is declared BETWEEN the two structures of the cycle (`B`, then `S`, then `A`): a `ref_to_uninit` owning member over a mutual owning cycle is refused AT THE MEMBER, `unsupported_annotation` (the audit found the refusal reached only by the atom-level backstop in two of the three declaration orders; the edg-backend makes all three refuse at the member: own_list_reject_marked_leaf.c is the list's, own_tree_reject_marked_link.c the tree's)
// Pre-registered from Audit C (build/m4.5f5/s3/auditor-report-3.md, issue 2; probe q1_marked3.c in /tmp/claude-1000/s/204128943183/scratchpad/audit-c/), before any run in the suite; one rejection at the marked member (UNSURE: as order 1, the c3 binary reached this order only at the atom backstop)
#include <cerastes.h>
#include <stdlib.h>

struct S;
struct A;

struct B {
  struct S *s;
  CERASTES_OWNING struct A *a;
  int v;
};

struct S {
  CERASTES_OWNING CERASTES_REF_TO_UNINIT struct A *head;  // <- here
};

struct A {
  CERASTES_OWNING struct B *b;
  int w;
};

void g(struct B *b)
    CERASTES_REQUIRES(b == NULL || cerastes_owns_block(b))
{
  if (b != NULL) {
    abort();
  }
}

void f(struct S *s)
    CERASTES_REQUIRES(s == NULL || cerastes_owns_block(s))
{
  if (s != NULL) {
    free(s->head);
    free(s);
  }
}
