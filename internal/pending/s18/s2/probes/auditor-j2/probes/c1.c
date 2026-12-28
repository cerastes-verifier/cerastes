#include "pre.h"
// check: the quantifier under the flag, the chain an argument of it
int arg(struct node *o, struct node *n, int have, const struct P *p, int m)
    LISTS
    CERASTES_REQUIRES(cerastes_reads_range(p, m) && 0 <= m && cerastes_forall(x_nonneg, p, m))
    GIVES
    CERASTES_ENSURES(r, cerastes_reads_range(p, m))
{
  if (n->next == NULL) {
    return 0;
  }
  STEP;
  CERASTES_CHECK(!have || cerastes_forall(x_or, p, m, n->next->value));
  STEP;
  return 1;
}
// chain in front of the quantifier
int front(struct node *o, struct node *n, int have, const struct P *p, int m)
    LISTS
    CERASTES_REQUIRES(cerastes_reads_range(p, m) && 0 <= m && cerastes_forall(x_nonneg, p, m))
    GIVES
    CERASTES_ENSURES(r, cerastes_reads_range(p, m))
{
  if (n->next == NULL) {
    return 0;
  }
  STEP;
  CERASTES_CHECK(!have || n->next->value <= 0 || cerastes_forall(x_or, p, m, 0));
  return 1;
}
// quantifier in front of the chain: the conjunct in front reads memory, C is dropped
int behind(struct node *o, struct node *n, int have, const struct P *p, int m)
    LISTS
    CERASTES_REQUIRES(cerastes_reads_range(p, m) && 0 <= m && cerastes_forall(x_nonneg, p, m))
    GIVES
    CERASTES_ENSURES(r, cerastes_reads_range(p, m))
{
  if (n->next == NULL) {
    return 0;
  }
  STEP;
  CERASTES_CHECK(cerastes_forall(x_nonneg, p, m) && (!have || n->next->value <= 2147483647));
  STEP;
  return 1;
}
