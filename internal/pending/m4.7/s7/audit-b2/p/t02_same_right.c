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
















































































struct holder { struct node **slot; };
void stash(struct holder *h, struct node **n) CERASTES_REQUIRES(cerastes_owns(h->slot)) CERASTES_ENSURES(cerastes_owns(h->slot) && h->slot == n) { h->slot = n; }
void f(struct node **n, struct node *l)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes(l) && nodes_count(*n) == 0)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == 0)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder)); if (h == NULL) { abort(); }
  h->slot = NULL; stash(h, n);
  CERASTES_INVARIANT(nodes(l))
  CERASTES_DECREASES(nodes_count(l))
  while (l != NULL) { CERASTES_UNFOLD(nodes(l)); struct node *t = l->next; free(l); l = t; }
  CERASTES_UNFOLD(nodes(l));
  struct node **q = h->slot; free(h);
  push(q, 1);
}
int main(void) { return 0; }
