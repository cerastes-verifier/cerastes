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
void fill(int *b)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b));
int main(void)
{
    static int line;
    fill(&line);
    struct node *n = make(1);
    if (n != NULL) { free(n); }
    return line > 0 ? 1 : 0;
}
