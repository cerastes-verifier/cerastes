// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 13 (record 0070's listed two-chunk limit, lifted by Silicon's `--exhaleMode=2` for a Viper file that declares a predicate; S58 (e)(i)): two instances of one predicate held (`a` and `b`, `a != b`) and a pointer `n = c ? a : b` that may alias either, the holder of a loop over the instance `nodes(n)`; verifies under the complete exhale (the lowering turns the conditional into a temporary on two paths, so greedy Silicon verifies it too: the file pins the shape the coordinator named; the shape greedy fails is pred_two_chunks_disjunct.c)
// Pre-registered from record 0071 item 13 and S58 (e)(i), before any run; verifies in both modes (kept Viper run both ways: verified under greedy Silicon and under `--exhaleMode=2`)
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

void spin_ternary(struct node *a, struct node *b, int c, int k)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != b && 0 <= k)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
  struct node *n = c ? a : b;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (n == NULL) {
      i++;
    } else {
      i++;
    }
  }
}
