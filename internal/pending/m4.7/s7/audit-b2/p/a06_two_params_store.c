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
















































































void f(struct node **n, struct node **m, int k)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && cerastes_owns(*m) && nodes(*m) && nodes_count(*n) < 5)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && cerastes_owns(*m) && nodes(*m) && nodes_count(*m) == cerastes_old_value(nodes_count(*m)) && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 2)
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*n) && nodes(*n) && 0 <= i && i <= 2 && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + i)
  CERASTES_DECREASES(2 - i)
  while (i < 2) { push(n, i); ++i; }
  if (m == n) { CERASTES_CHECK(k == k + 1 - 1); }
}
int main(void)
{ struct node *a = NULL; CERASTES_FOLD(nodes(a)); struct node *b = NULL; CERASTES_FOLD(nodes(b));
  push(&b, 1); f(&a, &b, 0); struct node *x = a; struct node *y = b; CERASTES_CHECK(nodes_count(x) == 2 && nodes_count(y) == 1);
  dispose_ref(&a); dispose_ref(&b); return 0; }
