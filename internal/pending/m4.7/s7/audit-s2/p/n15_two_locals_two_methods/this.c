#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void ug(void)
    CERASTES_ENSURES(1 == 1)
{
    *get() = 1;
}
int *w1(void) CERASTES_ENSURES(1 == 1) { static int a; static int b; a = 1; return &b; }
