#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct box
{
    CERASTES_OWNING int *item;
};
void inner(struct box *b)
CERASTES_REQUIRES(cerastes_owns(*b))
CERASTES_ENSURES(cerastes_owns(*b))
{
    free(b->item);
    b->item = NULL;
}
void outer(CERASTES_NOT_INVALIDATING struct box *b)
CERASTES_REQUIRES(cerastes_owns(*b))
CERASTES_ENSURES(cerastes_owns(*b))
{
    inner(b);
}
int main(void)
{
    struct box bx = {NULL};
    int v = 0;
    bx.item = (int *)malloc(sizeof(int));
    if (bx.item != NULL)
    {
        *bx.item = 1;
        int *keep = bx.item;
        outer(&bx);
        v = *keep;
    }
    free(bx.item);
    return v - v;
}
