#include <cerastes.h>
#include <stdlib.h>
#include <limits.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PREDICATE bool marks(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PURE int marks_count(struct node *n)
    CERASTES_REQUIRES(marks(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(marks(n))
{
  return cerastes_unfolding(marks(n), n == NULL ? 0 : 1 + marks_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

CERASTES_PREDICATE bool marks(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && marks(n->next) && marks_count(n->next) < INT_MAX);
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *marks_nil(void)
    CERASTES_ENSURES(r, marks(r) && r == NULL)
{
  CERASTES_FOLD(marks(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && r != NULL)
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
}

/* the recursion with two predicates: the next pointers may both be null */
void zip(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && marks(b))
    CERASTES_ENSURES(nodes(a) && marks(b)
                     && nodes_count(a) == cerastes_old_value(nodes_count(a))
                     && marks_count(b) == cerastes_old_value(marks_count(b)))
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

struct node *ret_empty(struct node *m)
    CERASTES_REQUIRES(marks(m))
    CERASTES_ENSURES(r, nodes(r) && marks(m))
{
  struct node *e = nodes_nil();
  return e;
}

struct node *ret_same(struct node *m)
    CERASTES_REQUIRES(nodes(m))
    CERASTES_ENSURES(r, nodes(m) && marks(r))
{
  return m;
}

void drop_q(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && marks(b))
    CERASTES_ENSURES(nodes(a))
{
}

void extra_unit(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && marks(b))
    CERASTES_ENSURES(nodes(a) && marks(b))
{
  CERASTES_FOLD(nodes(NULL));
}

void c_both_null(void)
{
  struct node *a = NULL;
  struct node *b = NULL;
  CERASTES_FOLD(nodes(a));
  CERASTES_FOLD(marks(b));
  keep(a, b);
  CERASTES_UNFOLD(nodes(a));
  CERASTES_UNFOLD(marks(b));
}

void c_zip_empties(void)
{
  struct node *a = NULL;
  struct node *b = NULL;
  CERASTES_FOLD(nodes(a));
  CERASTES_FOLD(marks(b));
  zip(a, b);
  CERASTES_UNFOLD(nodes(a));
  CERASTES_UNFOLD(marks(b));
}

void c_one_null_a(void)
{
  struct node *a = nodes_nil();
  struct node *e = marks_nil();
  struct node *b = marks_cons(e, 2);
  keep(a, b);
  CERASTES_UNFOLD(nodes(a));
  marks_dispose(b);
}

void c_one_null_b(void)
{
  struct node *e = nodes_nil();
  struct node *a = nodes_cons(e, 1);
  struct node *b = marks_nil();
  keep(a, b);
  nodes_dispose(a);
  CERASTES_UNFOLD(marks(b));
}

void c_distinct(void)
{
  struct node *e = nodes_nil();
  struct node *a = nodes_cons(e, 1);
  struct node *f = marks_nil();
  struct node *b = marks_cons(f, 2);
  zip(a, b);
  nodes_dispose(a);
  marks_dispose(b);
}

void c_same_nonnull(void)
{
  struct node *e = nodes_nil();
  struct node *x = nodes_cons(e, 1);
  keep(x, x);
  nodes_dispose(x);
}

void c_holds_one_null(void)
{
  struct node *a = NULL;
  struct node *b = NULL;
  CERASTES_FOLD(nodes(a));
  keep(a, b);
  CERASTES_UNFOLD(nodes(a));
}

void c_holds_one_list(void)
{
  struct node *e = nodes_nil();
  struct node *a = nodes_cons(e, 1);
  struct node *b = NULL;
  keep(a, b);
  nodes_dispose(a);
}

void c_leak_null(void)
{
  struct node *a = NULL;
  struct node *b = NULL;
  CERASTES_FOLD(nodes(a));
  CERASTES_FOLD(marks(b));
  keep(a, b);
  CERASTES_UNFOLD(nodes(a));
}
