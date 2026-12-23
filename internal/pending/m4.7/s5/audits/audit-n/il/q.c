#include <cerastes.h>
#include <stdlib.h>
struct node { struct node *next; int value; };
struct holder { struct node *head; };
CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}
void f_star(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
{ (void)n; }
void f_sub(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(n[0]) && nodes(n[0]))
{ (void)n; }
void f_padd(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*(n + 0)))
{ (void)n; }
void f_addr(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*&*n))
{ (void)n; }
void f_call(struct holder *h)
{ f_star(&h->head); }
