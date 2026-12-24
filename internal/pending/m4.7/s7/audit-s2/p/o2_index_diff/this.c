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
int scan(int k)
    CERASTES_ENSURES(1 == 1)
{
    static int buf[4];
    int *p = buf;
    while (p < buf + 4 && *p != k) CERASTES_INVARIANT(cerastes_owns_range(buf, 4)) { ++p; }
    return (int)(p - buf);
}
