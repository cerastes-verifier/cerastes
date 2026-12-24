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

void push(struct node **n, int v)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && *n != NULL && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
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

void dispose_ref(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && *n == NULL)
{
  struct node *first = *n;
  nodes_dispose(first);
  *n = NULL;
}

struct node *create(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL && nodes_count(r) == 0)
{
  struct node *z = NULL;
  CERASTES_FOLD(nodes(z));
  return z;
}

#define SHAPE(name, expr) \
  void name(int k, int j) { struct node *h = create(); struct node *g = create(); CERASTES_CHECK(expr); nodes_dispose(h); nodes_dispose(g); }
SHAPE(s_or, k == 0 || nodes_count(h) == 1)
SHAPE(s_and, k > 0 && nodes_count(h) == 1)
SHAPE(s_cond_then, k > 0 ? nodes_count(h) == 1 : true)
SHAPE(s_cond_else, k > 0 ? true : nodes_count(h) == 1)
SHAPE(s_and_or, (k > 0 && j > 0) || nodes_count(h) == 1)
SHAPE(s_and_of_or, k > 0 && (j > 0 || nodes_count(h) == 1))
SHAPE(s_or_or, k == 0 || j == 0 || nodes_count(h) == 1)
SHAPE(s_not, !(k > 0 && nodes_count(h) == 1))
SHAPE(s_two, nodes_count(h) == 1 || nodes_count(g) == 2)
SHAPE(s_after, nodes_count(h) == 0 || k == 0)
SHAPE(s_sum, k == 0 || nodes_count(h) + nodes_count(g) == 1)
SHAPE(s_same_twice, k == 0 || nodes_count(h) == 1 || nodes_count(h) == 2)
SHAPE(s_cond_guard, k == 0 || nodes_count(h) == 1 ? nodes_count(g) == 1 : j == 0)
