#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int cnt(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + cnt(n->next));
}
CERASTES_PURE int head(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : n->value);
}
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && cnt(n->next) < INT_MAX && 0 <= head(n->next) && head(n->next) < 2);
}
// a walk that writes every node a value the clause forbids; the loop closes each passed node by itself
void fill_bad(struct node *list)
    CERASTES_REQUIRES(nodes(list))
    CERASTES_ENSURES(nodes(list))
{
  struct node *n = list;
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(cnt(n))
  CERASTES_KEEPS(cnt(n) < INT_MAX, true)
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n->value = 50;
    n = n->next;
  }
}
void fill2_bad(struct node *list)
    CERASTES_REQUIRES(nodes(list) && cnt(list) < 100)
    CERASTES_ENSURES(nodes(list))
{
  struct node *n = list;
  CERASTES_INVARIANT(nodes(n) && cnt(n) < 100)
  CERASTES_DECREASES(cnt(n))
  CERASTES_KEEPS(cnt(n) < 100 && 0 <= head(n) && head(n) < 2, true)
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n->value = 50;
    n = n->next;
  }
}
int main(void)
{
  return 0;
}
