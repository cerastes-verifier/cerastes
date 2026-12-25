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

void take_first(struct node *n)
    CERASTES_REQUIRES(nodes(n) && n != NULL)
{
  CERASTES_UNFOLD(nodes(n));
  struct node *next = n->next;
  free(n);
  nodes_dispose(next);
}

struct node *make_empty(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  struct node *z = NULL;
  CERASTES_FOLD(nodes(z));
  return z;
}

// a return from the inner of two loops: the outer names x, the inner leaves x and y in the frame; must verify (frames come back at the landing) and must not verify with a false check
int g(int k)
    CERASTES_REQUIRES(0 <= k && k < 5)
{
  struct node *x = NULL;
  CERASTES_FOLD(nodes(x));
  int i = 0;
  CERASTES_INVARIANT(nodes(x) && 0 <= i && i <= 2 && nodes_count(x) == i)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    struct node *y = NULL;
    CERASTES_FOLD(nodes(y));
    int j = 0;
    CERASTES_INVARIANT(nodes(y) && 0 <= j && j <= 2 && nodes_count(y) == j)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      push(&y, j);
      ++j;
      if (j == k) {
        dispose_ref(&y);
        dispose_ref(&x);

        return 1;
      }
    }
    dispose_ref(&y);
    push(&x, i);
    ++i;
  }
  dispose_ref(&x);
  return 0;
}

int main(void)
{
  return g(1) - 1;
}
