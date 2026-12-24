// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 13 and 22: a function that gives up two lists keeps both instances and says `*a == NULL && *b == NULL` (two lone atoms with no instance are M8)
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


void destroy_both(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b) && *a == NULL && *b == NULL)
{
  struct node *p = *a;
  nodes_dispose(p);
  struct node *q = *b;
  nodes_dispose(q);
  *a = NULL;
  *b = NULL;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(NULL));
}

int main(void)
{
  struct node *e = NULL;
  CERASTES_FOLD(nodes(e));
  struct node *x = nodes_cons(e, 1);
  struct node *y = NULL;
  CERASTES_FOLD(nodes(y));
  destroy_both(&x, &y);
  CERASTES_CHECK(x == NULL && y == NULL);
  nodes_dispose(x);
  nodes_dispose(y);
  return 0;
}
