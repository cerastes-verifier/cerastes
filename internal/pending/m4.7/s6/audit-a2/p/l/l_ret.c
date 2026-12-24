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


struct holder { struct node *h; const struct node *ch; int n; bool f; };
int gi = 3;
struct node *mk(struct node *l, int v)
    CERASTES_REQUIRES(nodes(l)) CERASTES_ENSURES(r, nodes(r))
{ return l; }
int cnt(struct node *l, int v)
    CERASTES_REQUIRES(nodes(l)) CERASTES_ENSURES(nodes(l))
{ return v > 3 ? 1 : 0; }
bool flg(struct node *l, int v)
    CERASTES_REQUIRES(nodes(l)) CERASTES_ENSURES(nodes(l))
{ return v > 3; }
void vis(struct node *l, int v)
    CERASTES_REQUIRES(nodes(l)) CERASTES_ENSURES(nodes(l))
{ }
CERASTES_LEMMA(void lem(int v)
    CERASTES_REQUIRES(v >= 0)
    CERASTES_ENSURES(v >= 0)
{
})
int t(struct node *l, int i)
    CERASTES_REQUIRES(nodes(l) && 0 <= i && i < 3)
    CERASTES_ENSURES(r, nodes(l))
{
  int j = 0;
  CERASTES_INVARIANT(nodes(l) && 0 <= j && j <= 3) CERASTES_DECREASES(3 - j)
  while (j < 3) {
    if (j == i) return cnt(l, j + 1);
    j++;
  }
  if (i == 2) return flg(l, i + 1);
  return cnt(l, i + 2);
}
