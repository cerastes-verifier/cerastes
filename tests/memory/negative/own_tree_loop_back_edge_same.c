// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/own_tree_loop_two_instances.c
// Pins: 0073 item 6 (`a == b != NULL` at a loop's BACK EDGE; Audit A issue 1 (b), probe E11): the body makes `c` a copy of `a`: the entry holds `c == NULL`, and the back edge holds the instances over `a` and `c`, the same non-null pointer: the pair row `a == null || a != b` fails at the loop body's closing brace (the invariant's `c == NULL || c == a` keeps the exit state free of a leaked `c`)
// Pre-registered from record 0073 item 6 and the auditor's probe E11, before any run; one error at the back edge (UNSURE: the entry row and the invariant's `c == NULL || c == a` clause pass)
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void trees_loop_back(struct tree *a, int k)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && a != NULL && 0 <= k && k <= 100)
    CERASTES_ENSURES(a == NULL || cerastes_owns_block(a))
{
  struct tree *c = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && (a == NULL || cerastes_owns_block(a)) && (c == NULL || cerastes_owns_block(c)) && (c == NULL || c == a))
  CERASTES_DECREASES(k - i)
  while (i < k) {
    c = a;
    i++;
  }  // <- here
  if (c == a && a == NULL) {
    abort();
  }
}
