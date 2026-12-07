// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 13 (record 0070's listed limit, lifted; audit T's N5): a written `CERASTES_UNFOLD(nodes(p))` through a pointer of unknown alias: two instances held (`a`, `b`, `a != b`) and `p` one of them by the contract (`p == a || p == b`); greedy Silicon reports an `internal` `unfold.failed` ("Unfolding ... might fail"), `--exhaleMode=2` verifies; the `fold` right after gives the instance back
// Pre-registered from record 0071 item 13 and audit T's N5, before any run; verifies in both modes with the driver's `--exhaleMode=2`; twin: tests/memory/negative/pred_two_chunks_unfold_unheld.c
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

void open_alias(struct node *a, struct node *b, struct node *p)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != b && (p == a || p == b))
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
  (void)p;
  CERASTES_UNFOLD(nodes(p));
  CERASTES_FOLD(nodes(p));
}
