// expect: error leak @ L112
// mode: c23, c++20
// twin: tests/memory/pred_pair_two_predicates.c
// Pins: record 0076 item 22: an instance over a null pointer that is not handed back is a leak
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


CERASTES_PREDICATE bool marks(struct node *n);

CERASTES_PURE int marks_count(struct node *n)
    CERASTES_REQUIRES(marks(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(marks(n))
{
  return cerastes_unfolding(marks(n), n == NULL ? 0 : 1 + marks_count(n->next));
}

CERASTES_PREDICATE bool marks(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && marks(n->next) && marks_count(n->next) < INT_MAX);
}

struct node *marks_cons(struct node *rest, int value)
    CERASTES_REQUIRES(marks(rest) && marks_count(rest) < INT_MAX)
    CERASTES_ENSURES(r, marks(r) && r != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(marks(n));
  return n;
}

void marks_dispose(struct node *n)
    CERASTES_REQUIRES(marks(n))
    CERASTES_DECREASES(marks_count(n))
{
  CERASTES_UNFOLD(marks(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    marks_dispose(next);
  }
}

void keep(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && marks(b))
    CERASTES_ENSURES(nodes(a) && marks(b))
{
  (void)a;
  (void)b;
}

void drop(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && marks(b))
    CERASTES_ENSURES(nodes(a))
{
  (void)a;
  (void)b;
}  // <- here

void zip(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && marks(b))
    CERASTES_ENSURES(nodes(a) && marks(b) && nodes_count(a) == cerastes_old_value(nodes_count(a)) && marks_count(b) == cerastes_old_value(marks_count(b)))
    CERASTES_DECREASES(nodes_count(a))
{
  CERASTES_UNFOLD(nodes(a));
  CERASTES_UNFOLD(marks(b));
  if (a != NULL && b != NULL) {
    struct node *na = a->next;
    struct node *nb = b->next;
    zip(na, nb);
  }
  CERASTES_FOLD(nodes(a));
  CERASTES_FOLD(marks(b));
}

struct node *empty_beside(struct node *m)
    CERASTES_REQUIRES(marks(m))
    CERASTES_ENSURES(r, nodes(r) && marks(m))
{
  (void)m;
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

int main(void)
{
  struct node *a = NULL;
  CERASTES_FOLD(nodes(a));
  struct node *b = NULL;
  CERASTES_FOLD(marks(b));
  keep(a, b);
  zip(a, b);
  struct node *r = empty_beside(b);
  nodes_dispose(r);
  struct node *e = NULL;
  CERASTES_FOLD(nodes(e));
  struct node *one = nodes_cons(e, 1);
  keep(one, b);
  zip(one, b);
  struct node *f = NULL;
  CERASTES_FOLD(marks(f));
  struct node *two = marks_cons(f, 2);
  keep(a, two);
  zip(one, two);
  nodes_dispose(a);
  marks_dispose(b);
  nodes_dispose(one);
  marks_dispose(two);
  return 0;
}
