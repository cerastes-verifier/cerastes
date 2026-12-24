#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
void logf2(const char *f, ...)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(1 == 1);
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void u(void)
    CERASTES_ENSURES(1 == 1)
{
    static int n;
    logf2("x", &n);
    *get() = 1;
}
