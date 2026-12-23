// probe m06_third_param_place
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct holder {
  struct node *head;
  int tag;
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

void push(struct node **n, int value)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  struct node *first = *n;
  m->next = first;
  m->value = value;
  *n = m;
  CERASTES_FOLD(nodes(m));
}

void keep(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  (void)n;
}

void init_empty(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == 0)
{
  *n = NULL;
  CERASTES_FOLD(nodes(NULL));
}

void destroy(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && *n == NULL)
{
  struct node *old = *n;
  *n = NULL;
  nodes_dispose(old);
}

int third(int k, struct node *a, struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && 0 <= k)
    CERASTES_ENSURES(r, cerastes_owns(*n) && nodes(*n) && r == k && nodes_count(*n) == cerastes_old_value(nodes_count(*n)))
    CERASTES_DECREASES(k)
{
  if (k == 0) {
    return 0;
  }
  int k1 = k - 1;
  struct node *none = NULL;
  int x = third(k1, none, n);
  (void)a;
  return x; // WRONG postcondition: x == k - 1, not k
}
