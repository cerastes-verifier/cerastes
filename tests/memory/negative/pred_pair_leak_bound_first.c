// expect: error leak @ L63
// mode: c23, c++20
// twin: tests/memory/pred_pair_leak_bound.c
// Pins: record 0076 item 22: the leak bound of the first instance alone: one `nodes(NULL)` more than handed back where only the first pointer is null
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

void keep_first_null(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a == NULL && b != NULL)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
  CERASTES_FOLD(nodes(NULL));
}  // <- here

void keep_second_null(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != NULL && b == NULL)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
}  // @second

int main(void)
{
  struct node *e = NULL;
  CERASTES_FOLD(nodes(e));
  struct node *one = nodes_cons(e, 1);
  struct node *f = NULL;
  CERASTES_FOLD(nodes(f));
  keep_first_null(f, one);
  keep_second_null(one, f);
  nodes_dispose(one);
  nodes_dispose(f);
  return 0;
}
