// expect: rejected cerastes-unsupported_statement @ L32
// expect: rejected cerastes-unsupported_statement @ L52
// expect: rejected cerastes-unsupported_statement @ L72
// mode: c23, c++20
// twin: tests/memory/pred_loop_beside_site.c
// Pins: 0071 item 11 ('Any other `requires` atom than block sites over pointer parameters is refused as before, in `predicate_loop_ok`, `settle_predicate_loops` and `check.cpp`'s `predicate_loop_rules`', home M8): a user's predicate loop beside each of: a permission atom `cerastes_owns(*p)`, a range `cerastes_owns_range(p, k)` and a guarded site `p == NULL || cerastes_owns_block(p)`: `unsupported_statement` at the loop; the beside_site twin has the plain site
// Pre-registered from record 0071 item 11, before any run; three rejections: `unsupported_statement` at each `while` (the refusal's text names the atom class)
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

int tally_perm(int *p, int k)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= k)
    CERASTES_ENSURES(r, cerastes_owns(*p))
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

int tally_range(int *p, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, k) && 0 <= k)
    CERASTES_ENSURES(r, cerastes_owns_range(p, k))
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

int tally_guarded(int *p, int k)
    CERASTES_REQUIRES((p == NULL || cerastes_owns_block(p)) && 0 <= k)
    CERASTES_ENSURES(r, (p == NULL || cerastes_owns_block(p)))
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
