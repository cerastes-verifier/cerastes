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
void drop(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) { dispose(s->head); free(s); }
void f(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) { int i = 0; CERASTES_INVARIANT(i == 0 || i == 1) CERASTES_DECREASES(1 - i) while (i < 1) { if (s->id == 1) { exit(0); } i = i + 1; } drop(s); }
