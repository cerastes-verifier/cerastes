#include <cerastes.h>
#include <stdlib.h>
CERASTES_LEMMA(void lem(int v) CERASTES_ENSURES(v == v + 0) { })
int f(void)
{
    int *q = malloc(sizeof(int));
    if (q == NULL) { return 0; }
    CERASTES_GHOST(lem(*q));
    free(q);
    return 0;
}
