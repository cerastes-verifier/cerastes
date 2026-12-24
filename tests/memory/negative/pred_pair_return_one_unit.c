// expect: error permission @ L64
// mode: c23, c++20
// twin: tests/memory/pred_pair_return.c
// Pins: record 0076 item 22: two null instances promised and one held: refused at the return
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


struct node *companion([[maybe_unused]] struct node *a)
    CERASTES_REQUIRES(nodes(a))
    CERASTES_ENSURES(r, nodes(a) && nodes(r))
{
  if (a != NULL) {
    CERASTES_FOLD(nodes(NULL));
  }
  return NULL;  // <- here
}

int main(void)
{
  struct node *a = NULL;
  CERASTES_FOLD(nodes(a));
  struct node *r = companion(a);
  nodes_dispose(a);
  nodes_dispose(r);
  struct node *e = NULL;
  CERASTES_FOLD(nodes(e));
  struct node *one = nodes_cons(e, 1);
  struct node *s = companion(one);
  nodes_dispose(one);
  nodes_dispose(s);
  return 0;
}
