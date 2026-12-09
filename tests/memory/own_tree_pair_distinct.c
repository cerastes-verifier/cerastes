// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 6: two non-null trees at a call and at a return: `trees_pass_on` hands `a` and `b` to `trees_keep_two` and then `b` and `a` (the order swapped), each call and the return holding the two instances: the guarded pair row `a == null || a != b` passes for two held non-null instances
// Pre-registered from record 0073 item 6, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void trees_keep_two(struct tree *a, struct tree *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
    CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
{
  (void)a;
  (void)b;
}

void trees_pass_on(struct tree *a, struct tree *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && a != NULL && (b == NULL || cerastes_owns_block(b)) && b != NULL)
    CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
{
  trees_keep_two(a, b);
  trees_keep_two(b, a);
}
