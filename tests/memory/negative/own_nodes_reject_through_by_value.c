// expect: rejected cerastes-unsupported_annotation @ L23
// mode: c23, c++20
// twin: tests/memory/own_nodes_cycle_pair.c
// Pins: 0073 item 1 and "Not built" (home M8): a node's owning member to a non-node that reaches back by value: `aa` owns a `bb`, `bb` holds a `cc` by value, and `cc` owns an `aa`: the cycle of ownership runs through the by-value member `c`, refused at the owning member `b` of `aa` ("owning field `b` of `struct aa` makes `struct aa` own itself through `struct bb` (a cycle of ownership through a by-value member: M8)"), `unsupported_annotation`
// Pre-registered from Audit C (build/m4.5f5/s3/auditor-report-3.md, issue 1; probe q1_byval_c.c in /tmp/claude-1000/s/204128943183/scratchpad/audit-c/) (c3's output: `unsupported_annotation` at the owning field `b`), before any run in the suite; one rejection (the audit's other shapes q1_byval_b, d, e, f are refused too, d at two members)
#include <cerastes.h>
#include <stdlib.h>

struct aa;
struct bb;

struct cc {
  CERASTES_OWNING struct aa *a;
  int v;
};

struct bb {
  struct cc c;
  int w;
};

struct aa {
  CERASTES_OWNING struct bb *b;  // <- here
  int v;
};

void f(struct aa *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  p->v = 1;
}
