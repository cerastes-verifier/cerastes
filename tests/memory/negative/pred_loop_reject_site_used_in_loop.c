// expect: rejected cerastes-unsupported_statement @ L30
// mode: c23, c++20
// twin: tests/memory/pred_loop_beside_site.c
// Pins: 0071 item 11 (home M8): the loop body writes through the site's pointer `p`: the loop would carry `p`'s place beside the instance, which stays refused: `unsupported_statement` at the loop
// Pre-registered from record 0071 item 11, before any run; one rejection: `unsupported_statement` at the `while`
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

int tally(int *p, int k)
    CERASTES_REQUIRES(cerastes_owns_block(p) && 0 <= k)
    CERASTES_ENSURES(r, cerastes_owns_block(p))
{
  struct node *n = NULL;
  CERASTES_FOLD(nodes(NULL));
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {  // <- here
    if (n == NULL) {
      *p = i;
      i++;
    } else {
      i++;
    }
  }
  CERASTES_UNFOLD(nodes(n));
  return *p;
}
