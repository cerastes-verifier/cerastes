// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 items 5 and 7: a descent to the leftmost node with `for (;;)`, a write into it after the walk; the twin of the walk that loses the cursor's other subtree
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_mark_leftmost(struct tree *t)
    CERASTES_REQUIRES(t != NULL && (t == NULL || cerastes_owns_block(t)))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  struct tree *c = t;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  for (;;) {
    struct tree *next = c->left;
    if (next == NULL) {
      break;
    }
    c = next;
  }
  c->value = 0;
}
