// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 items 10 and 12 (a getter application as a loop's measure, over an instance of its invariant): `CERASTES_DECREASES(nodes_count(n))` on the loop that frees a list, `n` a PARAMETER that the loop assigns (a holder); Viper `decreases (G ? pg(n) : 0)`; the getter states `0 <= r` (S57 D2); framed by the loop's rows of item 10
// Pre-registered from record 0070 item 12, before any run; verifies in both modes: the count falls by one per iteration (the nested instance is smaller); after the loop the null list is unfolded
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
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == 0)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(rest)) + 1)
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

void nodes_free_all(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
}

int main(void)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_cons(a, 1);
  struct node *c = nodes_cons(b, 2);
  nodes_free_all(c);
  return 0;
}
