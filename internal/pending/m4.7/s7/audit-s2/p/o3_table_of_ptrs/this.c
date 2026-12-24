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
int sum(void)
    CERASTES_ENSURES(1 == 1)
{
    static int a;
    static int b;
    int *t[2] = { &a, &b };
    *t[0] = 1;
    return *t[1];
}
