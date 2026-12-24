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
typedef void on_fn(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));
static void on(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
    *p = 1;
}
static int f(void)
    CERASTES_ENSURES(1 == 1)
{
    static int n;
    on_fn *h = on;
    h(&n);
    return n;
}
int main(void) { return f() == 1 ? 0 : 1; }
