// expect: rejected cerastes-unsupported_annotation @ L20
// expect: rejected cerastes-unsupported_annotation @ L21
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_call_arg.c
// Pins: record 0071 item 6: a node variable that is marked gets no inserted `unfold`; the language has the markers on pointer parameters and members only (no marked local), so the shape is a `ref_to_uninit` node parameter whose contract holds the node's block site, which covers the list its `next` owns: 0069 item 4's rule (a marker beside such a site) refuses it, `unsupported_annotation` at the clauses, home M8 (as own_list_reject_marker_with_site.c, which marks a stack parameter)
// Pre-registered from record 0071 items 4 and 6 (the orchestrator's pin of a shape the record excludes without naming), before any run; two rejections, at the `requires` and the `ensures` line like own_list_reject_marker_with_site.c; UNSURE: the reader may name only one clause, or refuse the marker earlier at the parameter
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void node_marked(struct node *n CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns_block(n))  // <- here
    CERASTES_ENSURES(cerastes_owns_block(n))  // <- here
{
  n->value = 1;
}
