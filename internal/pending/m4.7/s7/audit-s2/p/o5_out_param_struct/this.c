#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct node { int v; struct node *next; };
struct node *make(int v)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));
void drop(void)
    CERASTES_ENSURES(1 == 1)
{
    struct node *n = make(1);
    if (n != NULL) { free(n); }
}
struct view { int *p; int n; };
static int first(struct view v)
    CERASTES_REQUIRES(v.n > 0 && cerastes_owns(*v.p))
    CERASTES_ENSURES(cerastes_owns(*v.p))
{
    return *v.p;
}
int f(void)
    CERASTES_ENSURES(1 == 1)
{
    static int s;
    struct view v = { &s, 1 };
    return first(v);
}
