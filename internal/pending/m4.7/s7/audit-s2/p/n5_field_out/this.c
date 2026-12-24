#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct w { int a; int n; };
struct w *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->a));
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    return &s;
}
void u(void)
    CERASTES_ENSURES(1 == 1)
{
    get()->a = 1;
}
