// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 items 1 and 8: a second getter over the same recursive predicate that reads a leaf and applies nothing: `nodes_head(n)` is `n == NULL ? 0 : n->value` under `unfolding nodes(n)` (the read is under the body's guard); `nodes_cons` states the head it gives, `nodes_peek` returns it, `main` checks the value through the contracts
// Pre-registered from record 0070 items 1, 3, 6 and 8, before any run; verifies in both modes: the getter's definition check passes (the read of `n->value` is guarded), `nodes_cons`'s `ensures` `nodes_head(r) == value` follows from the fold, `nodes_peek`'s result equals the getter's value, the check in `main` follows from the contracts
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

CERASTES_PURE int nodes_head(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : n->value);
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == 0)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(rest)) + 1 && nodes_head(r) == value)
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

int nodes_peek(struct node *n)
    CERASTES_REQUIRES(nodes(n) && 0 < nodes_count(n))
    CERASTES_ENSURES(r, nodes(n) && nodes_count(n) == cerastes_old_value(nodes_count(n)) && nodes_head(n) == cerastes_old_value(nodes_head(n)) && r == nodes_head(n))
{
  CERASTES_UNFOLD(nodes(n));
  int v = n->value;
  CERASTES_FOLD(nodes(n));
  return v;
}

int main(void)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_cons(a, 10);
  struct node *c = nodes_cons(b, 20);
  int top = nodes_peek(c);
  CERASTES_CHECK(top == 20);
  struct node *d = nodes_pop(c);
  struct node *f = nodes_pop(d);
  nodes_dispose_empty(f);
  (void)top;
  return 0;
}
