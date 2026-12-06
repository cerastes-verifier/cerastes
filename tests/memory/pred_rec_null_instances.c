// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 item 7 (audit A (record 0070 item 7: a null instance that no `ensures` hands back, a second one, is a `leak`; the il-analyst adds a `leak` row `perm(P(a)) <= write` at the return for each `ensures` instance of a nullable predicate)): the same shapes as the three leak twins, each handing back exactly one null instance
// Pre-registered from audit A (before the fixes land); verifies in both modes: `nodes_nil_once` folds one `nodes(NULL)` and returns it, `nodes_hand_back` takes one null instance and gives it back, `nodes_one_nil` returns the one `nodes_nil()` result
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

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_nil_once(void)
    CERASTES_ENSURES(r, nodes(r))
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

void nodes_hand_back(struct node *a)
    CERASTES_REQUIRES(nodes(a) && a == NULL)
    CERASTES_ENSURES(nodes(a))
{
  (void)a;
}

struct node *nodes_one_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  struct node *x = nodes_nil();
  return x;
}
