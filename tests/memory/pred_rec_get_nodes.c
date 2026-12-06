// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 items 1, 3, 6 and 8: `nodes` with the value clause `nodes_count(n->next) < INT_MAX` and its getter `nodes_count` (applies itself on `n->next`, `ensures(r, 0 <= r && r <= INT_MAX)`, the measure written `CERASTES_DECREASES(nodes(n))`): nil, cons (the bound in its `requires` is what the `fold` of `nodes(n)` needs), pop, is_empty (keeps the count), dispose of an empty list, main with two checks on the values the contracts carry
// Pre-registered from record 0070 items 1, 3, 6 and 8, before any run; verifies in both modes: the getter's definition check passes (the read of `n->next` is under the guard, `1 + nodes_count(n->next)` cannot overflow under the clause), `nodes_count`'s `ensures` is proved by Silicon (the step of the induction: `0 <= count(next)` and the clause), every `fold` row of `nodes_cons` holds (the block atom, the nested instance held, its liveness, the value clause), `main`'s checks follow from the contracts (the list has 2, then 0 nodes). UNSURE: the spelling of the null `fold` (P88 (c))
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

bool nodes_is_empty(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(n) && nodes_count(n) == cerastes_old_value(nodes_count(n)) && r == (nodes_count(n) == 0))
{
  CERASTES_UNFOLD(nodes(n));
  bool result = n == NULL;
  CERASTES_FOLD(nodes(n));
  return result;
}

void nodes_dispose_empty(struct node *n)
    CERASTES_REQUIRES(nodes(n) && nodes_count(n) == 0)
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    abort();
  }
}

int main(void)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_cons(a, 10);
  struct node *c = nodes_cons(b, 20);
  bool e = nodes_is_empty(c);
  CERASTES_CHECK(!e);
  struct node *d = nodes_pop(c);
  struct node *f = nodes_pop(d);
  bool g = nodes_is_empty(f);
  CERASTES_CHECK(g);
  nodes_dispose_empty(f);
  (void)e;
  (void)g;
  return 0;
}
