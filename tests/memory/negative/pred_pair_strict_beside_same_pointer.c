// expect: error permission @ L90
// mode: c23, c++20
// twin: tests/memory/pred_pair_strict_beside.c
// Pins: record 0076 item 22: one object passed for both predicates: the second instance is not held
// Pre-registered from record 0076 item 22 and Part L's build reports, before any verifier run of it (the encoder alone had read it); an outcome is a prediction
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


CERASTES_PREDICATE bool single(struct node *n)
{
  return cerastes_owns_block(n);
}

struct node *make_single(void)
    CERASTES_ENSURES(r, single(r))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 0;
  CERASTES_FOLD(single(n));
  return n;
}

void keep(struct node *a, struct node *b)
    CERASTES_REQUIRES(single(a) && nodes(b))
    CERASTES_ENSURES(single(a) && nodes(b))
{
  (void)a;
  (void)b;
}

int main(void)
{
  struct node *c = make_single();
  struct node *e = NULL;
  CERASTES_FOLD(nodes(e));
  keep(c, e);
  struct node *one = nodes_cons(e, 1);
  keep(c, c);  // <- here
  nodes_dispose(one);
  CERASTES_UNFOLD(single(c));
  free(c);
  return 0;
}
