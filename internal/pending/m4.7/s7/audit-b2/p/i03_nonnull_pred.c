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
















































































CERASTES_PREDICATE bool one(struct node *p) { return cerastes_owns_block(p) && nodes(p->next); }
void f(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && one(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && one(*n))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*n) && one(*n) && 0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) { struct node *t = *n; CERASTES_UNFOLD(one(t)); t->value = i; CERASTES_FOLD(one(t)); ++i; }
}
int main(void) { struct node *p = (struct node *)malloc(sizeof(struct node)); if (p == NULL) { abort(); } p->next = NULL; p->value = 3; CERASTES_FOLD(nodes(p->next)); CERASTES_FOLD(one(p));
  struct node *h = p; f(&h); struct node *q = h; CERASTES_UNFOLD(one(q)); struct node *r = q->next; free(q); nodes_dispose(r); return 0; }
