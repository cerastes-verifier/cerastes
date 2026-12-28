#include "pre.h"
// a node with an owned payload structure; a check's quantifier and a loop place through a pointer to the payload behind the link, read under a flag
struct bnode {
  CERASTES_OWNING struct bnode *next;
  CERASTES_OWNING struct P *pay;
  int value;
};
#define BL CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL) \
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL) \
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n)) \
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
#define BSTEP CERASTES_UNFOLD(cerastes_owns_block(o)); o->value = 3; CERASTES_FOLD(cerastes_owns_block(o))
int inside(struct bnode *o, struct bnode *n, int have)
    BL
{
  if (n->next == NULL || n->next->pay == NULL) {
    return 0;
  }
  BSTEP;
  if (have) {
    n->next->pay->x = 0;
    struct P *q = n->next->pay;
    CERASTES_CHECK(have != 0 && n->next->value <= 2147483647 && cerastes_forall(x_zero, q, 1)); // holds
  }
  return 1;
}
int flagged(struct bnode *o, struct bnode *n, int have)
    BL
{
  if (n->next == NULL || n->next->pay == NULL) {
    return 0;
  }
  BSTEP;
  struct P a = {0, 0};
  struct P *q = &a;
  if (have) {
    n->next->pay->x = 0;
  }
  q = have ? n->next->pay : &a;
  CERASTES_CHECK((!have || n->next->value <= 2147483647) && cerastes_forall(x_zero, q, 1)); // holds
  BSTEP;
  return 1;
}
int wrong_fact(struct bnode *o, struct bnode *n, int have)
    BL
{
  if (n->next == NULL || n->next->pay == NULL) {
    return 0;
  }
  BSTEP;
  struct P a = {0, 0};
  struct P *q = have ? n->next->pay : &a;
  CERASTES_CHECK((!have || n->next->value <= 2147483647) && cerastes_forall(x_zero, q, 1)); // N1 pay->x is anything where have
  return 1;
}
int wrong_reach(struct bnode *o, struct bnode *n, int have)
    BL
{
  if (n->next == NULL || n->next->pay == NULL) {
    return 0;
  }
  BSTEP;
  if (have) {
    n->next->pay->x = 0;
    struct P *q = n->next->pay;
    CERASTES_CHECK(have != 0 && n->next->value <= 2147483647 && cerastes_forall(x_zero, q, 2)); // N2 past the payload
  }
  return 1;
}
