#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void keep(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
int main(void)
{
    static int a;
    keep(&a);
    *get() = 1;
    return a;
}
