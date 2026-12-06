// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 item 6 (a `fold`'s argument may be a null pointer constant, P88 (c)): `CERASTES_FOLD(nodes(NULL))` and the same through a local; the instance is then unfolded (item 7: a null instance is not forgotten)
// Pre-registered from record 0070 item 6 (and P88 (c)), before any run; verifies in both modes: both functions fold a null instance and unfold it. UNSURE: the null constant's spelling (P88 (c): the ports use a local if it is not identifiable; then only `fold_null_constant` is regenerated)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void fold_null_constant(struct node *n)
    CERASTES_REQUIRES(n == NULL)
{
  CERASTES_FOLD(nodes(NULL));
  CERASTES_UNFOLD(nodes(n));
  (void)n;
}

void fold_null_local(struct node *z)
    CERASTES_REQUIRES(z == NULL)
{
  CERASTES_FOLD(nodes(z));
  CERASTES_UNFOLD(nodes(z));
  (void)z;
}
