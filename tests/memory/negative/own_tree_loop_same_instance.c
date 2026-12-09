// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/own_tree_loop_two_instances.c
// Pins: 0073 item 6 (`a == b != NULL` at a loop): the invariants hold the instances over `a` and over `b`, but `b` is a copy of `a` and non-null: the pair row `a == null || a != b` fails at the loop's entry: one `permission` at the invariant clause
// Pre-registered from record 0073 item 6, before any run; one error (UNSURE: the line is the invariant's clause that holds the second instance, as the list pins at a loop's entry; the back edge is unreachable) First-run correction (question 160): the C++ run printed EDG's warning #550 (`b` set but never used) for `(void)b;`; the use is now a comparison with NULL that aborts (an unreachable path, `b == a != NULL`).
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void trees_loop_same(struct tree *a, int k)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && a != NULL && 0 <= k && k <= 100)
    CERASTES_ENSURES(a == NULL || cerastes_owns_block(a))
{
  struct tree *b = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && (a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
  if (b == NULL) {
    abort();
  }
}
