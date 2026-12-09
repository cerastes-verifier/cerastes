// expect: rejected cerastes-unsupported_annotation @ L11
// expect: rejected cerastes-unsupported_annotation @ L12
// mode: c23, c++20
// twin: tests/memory/own_tree_leaf.c
// Pins: 0073 item 1 (home M8): a marked (`ref_to_uninit`) owning member of a tree node is refused at the member, `unsupported_annotation`
// Pre-registered from record 0073 item 1 and own_list_reject_marked_leaf.c, before any run; one rejection (UNSURE: which of the two links is reported; the marked one is) First-run correction (question 160): the build reports the node test's refusal at BOTH owning members, `left` and `right` (each is refused because the structure is no node); a second expect line was added, so the lines moved by one (the first correction, a move of the one line from `left` to `right`, misread the first run, which printed only the unexpected `right` error).
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING CERASTES_REF_TO_UNINIT struct tree *left;  // <- here
  CERASTES_OWNING struct tree *right;  // <- here
  int value;
};

void f(struct tree *t)
    CERASTES_REQUIRES(cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(t))
{
  (void)t;
}
