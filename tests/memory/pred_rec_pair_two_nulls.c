// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 22: `nodes_pair(a, b)` with two null lists, `nodes(NULL)` held twice: the counted row at the call and at the return
// Changed at session 6 (question 805; it was `negative/pred_rec_pair_two_nulls.c`, a pinned false alarm): `nodes_pair` no longer asks `a != b` (written because of the strict row, false for two null lists), and `e`'s `nodes(NULL)`, never reached behind the old error, is unfolded (it was a `leak`)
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

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest))
    CERASTES_ENSURES(r, nodes(r) && r != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(nodes(n));
  return n;
}

void nodes_pair(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
}

struct node *nodes_companion(struct node *a)
    CERASTES_REQUIRES(nodes(a))
    CERASTES_ENSURES(r, nodes(a) && nodes(r))
{
  (void)a;
  struct node *e = nodes_nil();
  struct node *d = nodes_cons(e, 0);
  return d;
}

struct node *nodes_pair_mixed(void)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *a = nodes_nil();
  [[maybe_unused]] struct node *e = nodes_nil();
  struct node *b = nodes_nil();
  nodes_pair(a, b);
  nodes_pair(b, a);
  CERASTES_UNFOLD(nodes(a));
  CERASTES_UNFOLD(nodes(e));
  return b;
}
