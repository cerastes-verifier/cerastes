// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 item 9 (`cerastes_old_value` in a loop invariant; the invariant itself holds no instance): `old((G ? pg(n) : d))` in the invariant, `n` a parameter the function never assigns and whose `requires` holds `nodes(n)` (no framing row is owed); the loop is an ordinary loop (no instance in the invariant, no `fold` or `unfold`), so the instance stays in the frame and the `ensures` count equals the old one
// Pre-registered from record 0070 item 9, before any run; verifies in both modes (the clause is `old(pg(n))` in bounds that the getter's `ensures` gives). UNSURE: the old value in an invariant of a loop that is not a predicate loop makes `n` a heap place today (a pointer used in the loop's invariant and declared outside it); if the first run shows a false alarm there, the form needs its own rule and the test moves to negative/ as a pin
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

struct node *nodes_pop(struct node *n)
    CERASTES_REQUIRES(nodes(n) && 0 < nodes_count(n))
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(n)) - 1)
{
  CERASTES_UNFOLD(nodes(n));
  struct node *next = n->next;
  free(n);
  return next;
}

void nodes_dispose_empty(struct node *n)
    CERASTES_REQUIRES(nodes(n) && nodes_count(n) == 0)
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    abort();
  }
}

void spin_old(struct node *n, int k)
    CERASTES_REQUIRES(nodes(n) && 0 <= k)
    CERASTES_ENSURES(nodes(n) && nodes_count(n) == cerastes_old_value(nodes_count(n)))
{
  (void)n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= cerastes_old_value(nodes_count(n)) && cerastes_old_value(nodes_count(n)) <= INT_MAX)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
}

int main(void)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_cons(a, 1);
  spin_old(b, 3);
  struct node *c = nodes_pop(b);
  nodes_dispose_empty(c);
  return 0;
}
