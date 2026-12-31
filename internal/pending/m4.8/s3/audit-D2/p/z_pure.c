#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; int id; };
struct s2 { CERASTES_OWNING struct node *list; CERASTES_OWNING int *x; };
struct rec { char name[16]; int id; };
struct srec { int id; };
struct pent { CERASTES_OWNING struct pent *next; CERASTES_OWNING struct srec *rec; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct hold { struct stack *s; int k; };
void dispose(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{ CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n)) while (n != NULL) { struct node *m = n->next; free(n); n = m; } }
CERASTES_PURE int len(const struct node *n) { return n == NULL ? 0 : 1; }
int f(struct node *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && len(n) == 1) CERASTES_ENSURES((n == NULL || cerastes_owns_block(n))) { return 1; }
