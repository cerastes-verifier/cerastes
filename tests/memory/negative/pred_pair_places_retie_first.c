// expect: error lifetime @ L67
// expect: error permission @ L68
// expect: error permission @ L68
// expect: error permission @ L68
// expect: error permission @ L68
// mode: c23, c++20
// twin: tests/memory/pred_pair_places_retie.c
// Pins: record 0076 item 22: the separation rows at a return, the first cell holding an unknown pointer: it is not shown outside the object of either place, nor held (the row of its own place, the row of the other place, the held row and the counted row)
// Written at session 6 after Part L's code, for a row that no other draft reaches alone; the expectation before any verifier run of it (the encoder alone had read it): not pre-registered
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

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && r != NULL && nodes_count(r) == cerastes_old_value(nodes_count(rest)) + 1)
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

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_dispose(next);
  }
}

void retie_first(struct node **a, struct node **b, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  (void)b;
  struct node *t = *a;
  nodes_dispose(t);
  *a = m;  // @store
}  // <- end

void retie_second(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  (void)a;
  struct node *t = *b;
  nodes_dispose(t);
  *b = NULL;  // @b
  CERASTES_FOLD(nodes(NULL));
}  // @endb

int main(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  struct node *y = NULL;
  CERASTES_FOLD(nodes(y));
  retie_first(&x, &y, NULL);
  retie_second(&x, &y);
  nodes_dispose(x);
  nodes_dispose(y);
  return 0;
}
