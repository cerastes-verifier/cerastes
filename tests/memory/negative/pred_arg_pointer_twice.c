// expect: error permission @ L103
// mode: c23, c++20
// twin: tests/memory/pred_arg_pointer.c
// Pins: record 0076 item 20: the value read is the instance's argument: the same element disposed twice is a call without the instance (the element holds a null list, so no dead pointer is read and this row stands alone)
// Pre-registered from record 0076 item 20 before Part A's code (session 6); the program or its expectation was corrected after its first run (question 160)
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

CERASTES_PURE int nodes_first(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : n->value);
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

void push(struct node **n, int v)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX && -10 <= v && v <= 10)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && *n != NULL && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1 && nodes_first(*n) == v)
{
  struct node *node = (struct node *)malloc(sizeof(struct node));
  if (node == NULL) {
    abort();
  }
  struct node *first = *n;
  node->next = first;
  node->value = v;
  CERASTES_FOLD(nodes(node));
  *n = node;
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

struct box {
  struct node *head;
};

struct node *make(int v)
    CERASTES_REQUIRES(-10 <= v && v <= 10)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *node = (struct node *)malloc(sizeof(struct node));
  if (node == NULL) {
    abort();
  }
  struct node *first = NULL;
  CERASTES_FOLD(nodes(first));
  node->next = first;
  node->value = v;
  CERASTES_FOLD(nodes(node));
  return node;
}

void dispose_next(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    nodes_dispose(n->next);
    free(n);
  }
}

int main(void)
{
  struct node *h = make(1);
  struct node *a[2];
  a[0] = h;
  nodes_dispose(a[0]);
  struct node *e = NULL;
  CERASTES_FOLD(nodes(e));
  a[1] = e;
  nodes_dispose(a[1]);
  nodes_dispose(a[1]);  // <- here
  struct node *i = make(2);
  struct box b;
  b.head = i;
  nodes_dispose(b.head);
  struct node **pp = (struct node **)malloc(sizeof(struct node *));
  if (pp == NULL) {
    abort();
  }
  struct node *j = make(3);
  *pp = j;
  nodes_dispose(*pp);
  free(pp);
  struct node *k = make(4);
  dispose_next(k);
  return 0;
}
