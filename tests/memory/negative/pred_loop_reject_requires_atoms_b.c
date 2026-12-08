// expect: rejected cerastes-unsupported_statement @ L42
// expect: rejected cerastes-unsupported_statement @ L62
// expect: rejected cerastes-unsupported_statement @ L82
// mode: c23, c++20
// twin: tests/memory/pred_loop_beside_site.c
// Pins: 0071 item 11 ('Any other `requires` atom than block sites over pointer parameters is refused as before, in `predicate_loop_ok`, `settle_predicate_loops` and `check.cpp`'s `predicate_loop_rules`', home M8): a user's predicate loop beside a block site through a load (`cerastes_owns_block(b->q)`), through a global (`cerastes_owns_block(g)`) and a site over a structure with a non-list owning leaf (`b` of `struct cbox { CERASTES_OWNING int *q; }`: its closure holds the atom `b->q == NULL || cerastes_owns_block(b->q)`, over a load, not a list instance): `unsupported_statement` at the loop
// Pre-registered from record 0071 item 11, before any run; three rejections: `unsupported_statement` at each `while` (UNSURE: that nothing refuses the contracts earlier: a site through a load or a global is accepted by 0047 as read)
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

struct box {
  int *q;
};

struct cbox {
  CERASTES_OWNING int *q;
};

int *g;

int tally_load(struct box *b, int k)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns_block(b->q) && 0 <= k)
    CERASTES_ENSURES(r, cerastes_owns_block(b) && cerastes_owns_block(b->q))
{
  struct node *n = NULL;
  CERASTES_FOLD(nodes(NULL));
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {  // <- here
    if (n == NULL) {
      i++;
    } else {
      i++;
    }
  }
  CERASTES_UNFOLD(nodes(n));
  return 0;
}

int tally_global(int k)
    CERASTES_REQUIRES(cerastes_owns_block(g) && 0 <= k)
    CERASTES_ENSURES(r, cerastes_owns_block(g))
{
  struct node *n = NULL;
  CERASTES_FOLD(nodes(NULL));
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {  // <- here
    if (n == NULL) {
      i++;
    } else {
      i++;
    }
  }
  CERASTES_UNFOLD(nodes(n));
  return 0;
}

int tally_owning_leaf(struct cbox *b, int k)
    CERASTES_REQUIRES(cerastes_owns_block(b) && 0 <= k)
    CERASTES_ENSURES(r, cerastes_owns_block(b))
{
  struct node *n = NULL;
  CERASTES_FOLD(nodes(NULL));
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {  // <- here
    if (n == NULL) {
      i++;
    } else {
      i++;
    }
  }
  CERASTES_UNFOLD(nodes(n));
  return 0;
}
