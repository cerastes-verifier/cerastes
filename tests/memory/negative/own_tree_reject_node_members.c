// expect: rejected cerastes-unsupported_annotation @ L11
// expect: rejected cerastes-unsupported_annotation @ L12
// mode: c23, c++20
// twin: tests/memory/own_tree_leaf.c
// Pins: 0073 item 1 (home M8): every other member of a tree node must be one a read predicate's pointee may hold: a non-owning pointer to `int` makes the structure no node, so its owning link is refused, `unsupported_annotation` at the owning member
// Pre-registered from record 0073 item 1 and own_list_reject_node_members.c, before any run; one rejection (UNSURE: which owning member of the two the reader reports first: the registration is the first, `left`) First-run correction (question 160): the build reports the node test's refusal at BOTH owning members, `left` and `right` (each is refused because the structure is no node); a second expect line was added, so the lines moved by one (the first correction, a move of the one line from `left` to `right`, misread the first run, which printed only the unexpected `right` error).
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;  // <- here
  CERASTES_OWNING struct tree *right;  // <- here
  int *aux;
};

int ident(int a)
{
  return a;
}
