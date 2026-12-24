// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 22: two instances of one predicate over two plain parameters: the recursion passes both next pointers, which may both be null, and so do the callers
// Pre-registered from record 0076 item 22 and Part L's build reports, before any verifier run of it (the encoder alone had read it); the program was corrected after its first run (question 160), its expectation unchanged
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


struct node *append(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && 0 <= nodes_count(a) && nodes_count(a) <= 1000 && 0 <= nodes_count(b) && nodes_count(b) <= 1000)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(a)) + cerastes_old_value(nodes_count(b)))
    CERASTES_DECREASES(nodes_count(a))
{
  CERASTES_UNFOLD(nodes(a));
  if (a == NULL) {
    return b;
  }
  struct node *next = a->next;
  struct node *rest = append(next, b);
  a->next = rest;
  CERASTES_FOLD(nodes(a));
  return a;
}

int main(void)
{
  struct node *a = NULL;
  CERASTES_FOLD(nodes(a));
  struct node *b = NULL;
  CERASTES_FOLD(nodes(b));
  struct node *empty = append(a, b);
  nodes_dispose(empty);
  struct node *c = NULL;
  CERASTES_FOLD(nodes(c));
  struct node *d = NULL;
  CERASTES_FOLD(nodes(d));
  struct node *one = nodes_cons(d, 1);
  struct node *left = append(c, one);
  struct node *e = NULL;
  CERASTES_FOLD(nodes(e));
  struct node *two = nodes_cons(e, 2);
  struct node *both = append(left, two);
  nodes_dispose(both);
  return 0;
}
