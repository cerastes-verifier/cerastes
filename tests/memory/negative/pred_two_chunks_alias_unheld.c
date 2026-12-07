// expect: error lifetime @ L28
// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/pred_two_chunks_alias.c
// Pins: 0071 item 13 (Audit A's N2 and report 4's twin rule): the alias positive's `n = c ? a : b` with a pointer `p` the function knows nothing about in the place of `b`: the loop's entry row for `nodes(n)` is the user's `permission` error on the path where `n` is `p`; under `--exhaleMode=2` the only report
// Pre-registered from record 0071 item 13 and S58 (e)(i), before any run; one error: `permission` at the invariant clause (the entry row); UNSURE: a `lifetime` at the use of `p` in the conditional may also be reported (as in pred_two_chunks_fold_nested.c) First-run correction (question 160), confirmed by the orchestrator; record 0071 item 4 (an unset or unheld leaf also fails its separation row); also the existing `lifetime` rule: the build also reports `lifetime` at the conditional `n = c ? a : p` (the use of `p`), one line before the loop's invariant, the permission standing at the invariant; two errors, one cause; `cerastes_live(p)` is refused beside the instances (0069 item 4, probed); the expect lines moved by one for the added line.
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

void spin_ternary(struct node *a, struct node *b, struct node *p, int c, int k)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != b && 0 <= k)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
  struct node *n = c ? a : p;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= k)  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (n == NULL) {
      i++;
    } else {
      i++;
    }
  }
}
