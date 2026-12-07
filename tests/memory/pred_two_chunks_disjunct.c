// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 13 (S58 (e)(i), the aliasing positive that GREEDY Silicon fails): two instances of one predicate held (`a`, `b`, `a != b`) and a third pointer `p` that the contract says is one of them (`p == a || p == b`), the holder of a loop over `nodes(p)`: the entry row's `perm(P(p)) >= write` has two chunks and an alias that is a disjunction; greedy exhale reports an `internal` entry-check error (the two-chunk limit of record 0070), `--exhaleMode=2` verifies it (kept Viper run both ways at the Part T session)
// Pre-registered from record 0071 item 13 and S58 (e)(i), before any run; verifies in both modes with the driver's `--exhaleMode=2`; twins: tests/memory/negative/pred_two_chunks_loop_entry.c (the same loop without the disjunct), and ..._call_held.c and ..._fold_nested.c (a call and a fold over the same two held instances, without the disjunct)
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

void spin_alias(struct node *a, struct node *b, struct node *p, int k)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != b && (p == a || p == b) && 0 <= k)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(nodes(p) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
}
