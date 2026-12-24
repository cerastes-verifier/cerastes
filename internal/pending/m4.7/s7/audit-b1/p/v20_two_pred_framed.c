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
















































































CERASTES_PREDICATE bool cell1(struct node *n) { return n != NULL && cerastes_owns_block(n); }
void f(int k) CERASTES_REQUIRES(0 <= k && k < 100)
{ struct node *head = create(); struct node *c = (struct node *)malloc(sizeof(struct node)); if (c == NULL) { abort(); } c->next = NULL; c->value = 1; CERASTES_FOLD(cell1(c)); int i = 0;
  CERASTES_INVARIANT(cell1(c) && 0 <= i && i <= k) CERASTES_DECREASES(k - i)
  while (i < k) { CERASTES_UNFOLD(cell1(c)); c->value = i; CERASTES_FOLD(cell1(c)); ++i; }
  push(&head, 1); dispose_ref(&head); CERASTES_UNFOLD(cell1(c)); free(c); }
int main(void) { f(3); return 0; }
