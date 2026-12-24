// expect: error permission @ L88
// mode: c23, c++20
// twin: tests/memory/pred_pair_swap.c
// Pins: record 0076 item 22: one place passed twice is refused: its cell is held once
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


void need_count(struct node **p, int k)
    CERASTES_REQUIRES(cerastes_owns(*p) && nodes(*p) && nodes_count(*p) == k)
    CERASTES_ENSURES(cerastes_owns(*p) && nodes(*p) && nodes_count(*p) == k)
{
  (void)p;
  (void)k;
}

void swap(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b) && nodes_count(*a) == cerastes_old_value(nodes_count(*b)) && nodes_count(*b) == cerastes_old_value(nodes_count(*a)))
{
  struct node *t = *a;
  *a = *b;
  *b = t;
}

int main(void)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  struct node *e = NULL;
  CERASTES_FOLD(nodes(e));
  struct node *y = nodes_cons(e, 1);
  swap(&x, &y);
  need_count(&x, 1);
  need_count(&y, 0);
  struct node *u = NULL;
  CERASTES_FOLD(nodes(u));
  struct node *v = NULL;
  CERASTES_FOLD(nodes(v));
  swap(&u, &u);  // <- here
  nodes_dispose(x);
  nodes_dispose(y);
  nodes_dispose(u);
  nodes_dispose(v);
  return 0;
}
