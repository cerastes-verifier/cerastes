// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 6 at a loop's entry and back edge: two tree instances over parameters that may both be empty in one loop's invariants, an integer measure written (two instances give no implied measure); record 0071's strict row failed at both (`own_list_limit_loop_two_empty.c`)
// Pre-registered from record 0073 items 6 and 10, before any run; verifies in both modes (UNSURE: a counting loop beside two instances it does not use) First-run correction (question 160): clang and GCC (-Wunused-parameter) rejected the file natively; `(void)a; (void)b;` follows the loop.
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void trees_loop(struct tree *a, struct tree *b, int k)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)) && 0 <= k && k <= 100)
    CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && (a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
  (void)a;
  (void)b;
}
