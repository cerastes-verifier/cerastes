// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 6 (question 568): two instances of one node predicate that may both be empty at one hand-over: `trees_keep_two` holds `a` and `b` at its entry and hands both back at its return (the guarded pair row at the return), and `main` passes NULL twice (at the call: two null instances, the second made by the null fold the pair rule adds); record 0071's strict row reported a false alarm at both
// Pre-registered from record 0073 item 6, before any run; verifies in both modes (replaces the pinned false alarm of two empty lists for trees)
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

int main(void)
{
  trees_keep_two(NULL, NULL);
  return 0;
}
