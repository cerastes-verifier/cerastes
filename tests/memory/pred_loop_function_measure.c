// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 item 12 (a getter application as a function's measure: over an instance of its `requires`, `a` a bare parameter): `nodes_walk` recurses on the next node after an `unfold`, `CERASTES_DECREASES(nodes_count(n))`; Viper `decreases (G ? pg(n) : 0)` on the method, read in the caller's entry heap and the callee's at the call (S57 (e)); the count is unchanged (the `ensures`)
// Pre-registered from record 0070 item 12, before any run; verifies in both modes: `nodes_get_sum`'s shape of S57 (e) without the sum; the callee's instance `nodes(next)` is held at the call after the `unfold`, so the callee's measure is read there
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

void nodes_walk(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n) && nodes_count(n) == cerastes_old_value(nodes_count(n)))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    nodes_walk(next);
  }
  CERASTES_FOLD(nodes(n));
}

int main(void)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_cons(a, 1);
  struct node *c = nodes_cons(b, 2);
  nodes_walk(c);
  struct node *d = nodes_pop(c);
  struct node *e = nodes_pop(d);
  nodes_dispose_empty(e);
  return 0;
}
