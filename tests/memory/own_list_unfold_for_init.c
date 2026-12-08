// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, a `for` initialization: as an expression (`for (i = n->value = 0; ...)`) and as a declaration (`for (int j = n->value; ...)`), each the first use of `n` in its function; the `unfold` stands before the loop, which is an ordinary counted loop (its condition and step and body dereference nothing) and is not a predicate loop
// Pre-registered from record 0071 item 6 (Audit B, SF1), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_for_expr(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  int i;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  for (i = n->value = 0; i < 3; i++) {
  }
  CERASTES_CHECK(n->value == 0);
}

void node_for_decl(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  for (int j = n->value; i < 3; i++) {
    if (j > 0) {
      abort();
    }
  }
}
