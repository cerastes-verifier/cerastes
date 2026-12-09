// expect: error invalid-free @ L33
// expect: error invalid-free @ L33
// expect: error invalid-free @ L33
// expect: error permission @ L36
// expect: error permission @ L36
// expect: error leak @ L37
// mode: c23, c++20
// twin: tests/memory/own_tree_loop_ordinary_loads_root.c
// Pins: 0073 item 13 for a holder of a tree: the loop frees `f->root`: the place has liveness only: one error at the `free` call
// Pre-registered from record 0073 item 13, before any run; one error (UNSURE: category, as own_list_loop_ordinary_frees_head.c) Corrected after the first run (question 160, 498's precedent for added rows; the reason): the loop's one cause (`free(f->root)`) is reported as several rows, the first at the use of the head: three `invalid-free` at the free, two `permission` at the `return` and one `leak` at the closing brace. S59's single-error twin was a hand-written fixture; the tool's loop place snapshot (il-analyst-l-report-1, fact 1) adds the rows. 
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct forest {
  CERASTES_OWNING struct tree *root;
};

int forest_free_roots(struct forest *f, int k)
    CERASTES_REQUIRES(cerastes_owns_block(f) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(f) && 0 <= r && r <= k)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    free(f->root);  // <- here
    i++;
  }
  return 0;
}
