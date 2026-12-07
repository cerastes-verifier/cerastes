// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 item 10 (the pair row `a != b` per pair of instances of one invariant, strict, at entry and at the back edge): two nullable instances over two pointers that the function knows to differ (`a != b` in the `requires`; one of them is null at the call, the other not)
// Pre-registered from record 0070 item 10, before any run; verifies in both modes: the function takes two lists with `a != b`, the loop holds both, `pair_user` calls it with a null list and a one-node list and returns the non-null one
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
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

void spin_pair(struct node *a, struct node *b, int k)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != b && 0 <= k)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && nodes(b) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
}

struct node *pair_user(void)
    CERASTES_ENSURES(r, nodes(r) && r != NULL)
{
  struct node *a = nodes_nil();
  struct node *e = nodes_nil();
  struct node *b = nodes_cons(e, 1);
  spin_pair(a, b, 2);
  CERASTES_UNFOLD(nodes(a));
  return b;
}

int main(void)
{
  struct node *r = pair_user();
  CERASTES_UNFOLD(nodes(r));
  struct node *rest = r->next;
  free(r);
  if (rest != NULL) {
    abort();
  }
  CERASTES_UNFOLD(nodes(rest));
  return 0;
}
