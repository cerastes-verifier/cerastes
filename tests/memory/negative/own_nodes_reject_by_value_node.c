// expect: rejected cerastes-unsupported_annotation @ L18
// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_nodes_cycle_pair.c
// Pins: 0073 item 1 and "Not built" (home M8): a node with a by-value member that reaches back: `struct bb` owns a `struct aa` and `struct aa` owns a `struct bb`, but `bb` also holds an `aa` BY VALUE (`inner`): the cycle runs through a by-value member, so `bb` is not a node and its owning member `a` is refused at the member, `unsupported_annotation`, naming M8 ("`struct bb` is not a node because of member `inner`, a structure by value"); the mutual cycle without the by-value member is own_nodes_cycle_pair.c (verifies); own_list_reject_cycle_by_value.c covers only the non-node branch
// Pre-registered from Audit C (build/m4.5f5/s3/auditor-report-3.md, issue 1; probe q1_byval_a.c in /tmp/claude-1000/s/204128943183/scratchpad/audit-c/) (c3's output: `unsupported_annotation` at the member `a`), before any run in the suite; one rejection First-run correction (question 160; the orchestrator's instruction after the edg-backend's rejections run, which shows it on c2, c3 and c4): the build reports TWO rejections for this shape, one at the owning member `a` ("`struct bb` is not a node because of member `inner`") and one at the by-value member `inner` itself ("the member `inner` of struct bb makes `struct bb` own itself through `struct aa` (a cycle of ownership through a by-value member: M8)"), both one cause; a second expect line was added, so the lines moved by one (member `a` L17 -> L18, member `inner` is the new L19)
#include <cerastes.h>
#include <stdlib.h>

struct bb;

struct aa {
  CERASTES_OWNING struct bb *b;
  int v;
};

struct bb {
  CERASTES_OWNING struct aa *a;  // <- here
  struct aa inner;
};

void f(struct aa *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
{
  if (p != NULL) {
    abort();
  }
}
