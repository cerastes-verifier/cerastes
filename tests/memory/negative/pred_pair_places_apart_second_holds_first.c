// expect: error permission @ L86
// expect: error permission @ L86
// mode: c23, c++20
// twin: tests/memory/pred_pair_places_apart.c
// Pins: record 0076 item 22: the separation of the first place from the second instance: the second list may be the node that holds the first place (the separation row, and the counted row on the other path)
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

void two_places(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  (void)a;
  (void)b;
}

void place_and_plain(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  (void)a;
  (void)m;
}

void link_then_local(int flag)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 0;
  struct node *p = NULL;
  if (flag != 0) {
    p = n;
  }
  CERASTES_FOLD(nodes(NULL));
  two_places(&n->next, &p);  // <- here
  struct node *t = n->next;
  nodes_dispose(t);
  nodes_dispose(p);
  free(n);
}

void local_then_link(int flag)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 0;
  (void)flag;  // @usesecond
  struct node *p = NULL;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(NULL));  // @second
  two_places(&p, &n->next);
  struct node *t = n->next;
  nodes_dispose(t);
  nodes_dispose(p);
  free(n);
}

void link_and_parameter(int flag)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 0;
  (void)flag;  // @usethird
  struct node *m = NULL;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(NULL));  // @third
  place_and_plain(&n->next, m);
  struct node *t = n->next;
  nodes_dispose(t);
  nodes_dispose(m);
  free(n);
}

int main(void)
{
  link_then_local(0);
  local_then_link(1);
  link_and_parameter(1);
  return 0;
}
