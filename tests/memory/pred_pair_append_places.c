// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 22: two instances of one predicate over two places: `append` by reference, its recursion and its callers with both lists empty (two cells of one block), one empty and both non-empty; the counts follow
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


void need_count(struct node **p, int k)
    CERASTES_REQUIRES(cerastes_owns(*p) && nodes(*p) && nodes_count(*p) == k)
    CERASTES_ENSURES(cerastes_owns(*p) && nodes(*p) && nodes_count(*p) == k)
{
  (void)p;
  (void)k;
}

struct holder {
  struct node *x;
  struct node *y;
};

void append(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b) && 0 <= nodes_count(*a) && nodes_count(*a) <= 1000 && 0 <= nodes_count(*b) && nodes_count(*b) <= 1000)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b) && *b == NULL && nodes_count(*a) == cerastes_old_value(nodes_count(*a)) + cerastes_old_value(nodes_count(*b)))
    CERASTES_DECREASES(nodes_count(*a))
{
  struct node *first = *a;
  if (first == NULL) {
    *a = *b;
    *b = NULL;
  } else {
    CERASTES_UNFOLD(nodes(first));
    append(&first->next, b);
    CERASTES_FOLD(nodes(first));
  }
}

int main(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->x = NULL;
  h->y = NULL;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(NULL));
  append(&h->x, &h->y);
  need_count(&h->x, 0);
  struct node *p = h->x;
  nodes_dispose(p);
  struct node *q = h->y;
  nodes_dispose(q);
  free(h);
  struct node *e = NULL;
  CERASTES_FOLD(nodes(e));
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  struct node *y = nodes_cons(e, 2);
  append(&x, &y);
  need_count(&x, 1);
  nodes_dispose(y);
  struct node *f = NULL;
  CERASTES_FOLD(nodes(f));
  struct node *z = nodes_cons(f, 3);
  append(&x, &z);
  need_count(&x, 2);
  nodes_dispose(x);
  nodes_dispose(z);
  return 0;
}
