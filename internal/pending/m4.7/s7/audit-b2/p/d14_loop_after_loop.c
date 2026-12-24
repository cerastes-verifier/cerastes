#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>
struct node { struct node *next; int value; };
CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PURE int nodes_count(struct node *n) CERASTES_REQUIRES(nodes(n)) CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX) CERASTES_DECREASES(nodes(n))
{ return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next)); }
CERASTES_PREDICATE bool nodes(struct node *n)
{ return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX); }
void push(struct node **n, int v)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && *n != NULL && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
{ struct node *node = (struct node *)malloc(sizeof(struct node)); if (node == NULL) { abort(); }
  struct node *first = *n; node->next = first; node->value = v; CERASTES_FOLD(nodes(node)); *n = node; }
void nodes_dispose(struct node *n) CERASTES_REQUIRES(nodes(n)) CERASTES_DECREASES(nodes_count(n))
{ CERASTES_UNFOLD(nodes(n)); if (n != NULL) { struct node *next = n->next; free(n); nodes_dispose(next); } }
void dispose_ref(struct node **n) CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n)) CERASTES_ENSURES(cerastes_owns(*n) && *n == NULL)
{ struct node *first = *n; nodes_dispose(first); *n = NULL; }
struct node *create(void) CERASTES_ENSURES(r, nodes(r) && r == NULL && nodes_count(r) == 0)
{ struct node *z = NULL; CERASTES_FOLD(nodes(z)); return z; }
















































































void f(struct node **n, int k)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && 0 <= k && k < 3 && nodes_count(*n) < 5)
    CERASTES_ENSURES(cerastes_owns(*n) && *n == NULL)
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*n) && nodes(*n) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) { push(n, i); ++i; if (i == 1) { continue; } }
  struct node *cur = *n;
  CERASTES_INVARIANT(nodes(cur))
  CERASTES_DECREASES(nodes_count(cur))
  while (cur != NULL) { CERASTES_UNFOLD(nodes(cur)); struct node *t = cur->next; free(cur); cur = t; }
  CERASTES_UNFOLD(nodes(cur));
  *n = NULL;
}
int main(void) { struct node *a = NULL; CERASTES_FOLD(nodes(a)); f(&a, 2); return 0; }
