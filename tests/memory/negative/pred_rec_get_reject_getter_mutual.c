// expect: rejected cerastes-unsupported_annotation @ L21
// expect: rejected cerastes-unsupported_annotation @ L27
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_nodes.c
// Pins: 0070 item 8 (audit B issue 2; home M8: among getters the only cycle is a self-application): two getters that apply each other on the nested instance
// Pre-registered from record 0070 items 1 and 8 and audit B, before any run; two rejections: `unsupported_annotation` at each getter's definition line ("mutual recursion between `pure` functions", home M8, decision 0062 item 10); corrected by hand after the first run (question 160): the tool reports the function, not the application (old: the two application lines) (tags and lines are the audit's probe outputs at snapshot 5376f154: the first run after the fixes corrects them by hand)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int c2(struct node *n)
    CERASTES_REQUIRES(nodes(n));

CERASTES_PURE int c1(struct node *n)  // <- here
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : c2(n->next));
}

CERASTES_PURE int c2(struct node *n)  // <- here
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : c1(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}
