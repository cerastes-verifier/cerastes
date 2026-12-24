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
















































































struct node *rev(struct node *list) CERASTES_REQUIRES(nodes(list) && nodes_count(list) < 1000)
  CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(list)))
{ struct node *cur = list; struct node *out = create(); push(&out, 1); dispose_ref(&out); CERASTES_FOLD(nodes(out));
  CERASTES_INVARIANT(nodes(cur) && nodes(out) && nodes_count(cur) + nodes_count(out) == cerastes_old_value(nodes_count(list)) && nodes_count(out) < 1000 && nodes_count(cur) < 1000)
  CERASTES_DECREASES(nodes_count(cur))
  while (cur != NULL) { CERASTES_UNFOLD(nodes(cur)); struct node *next = cur->next; cur->next = out; CERASTES_FOLD(nodes(cur)); out = cur; cur = next; }
  CERASTES_UNFOLD(nodes(cur));
  return out; }
int main(void) { struct node *h = create(); push(&h, 1); struct node *r = rev(h); nodes_dispose(r); return 0; }
