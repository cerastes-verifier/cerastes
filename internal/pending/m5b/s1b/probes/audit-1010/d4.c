#include <cerastes.h>
#include <stddef.h>
struct node { struct node *next CERASTES_OWNING; int v; };
struct pt { int x; };
void take(struct node *n CERASTES_OWNING, struct pt *q);
CERASTES_OWNING struct node *give2(struct pt *q);
void twice(int **pp CERASTES_OWNING, struct pt *q);
int f1(struct node *n CERASTES_OWNING) { struct pt a; a.x = 1; take(n, &a); CERASTES_CHECK(a.x == 1); return a.x; }
