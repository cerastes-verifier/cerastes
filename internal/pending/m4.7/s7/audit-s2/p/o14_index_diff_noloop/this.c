#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void ug(void) CERASTES_ENSURES(1 == 1) { *get() = 1; }
int scan(int k)
    CERASTES_ENSURES(1 == 1)
{
    static int buf[4];
    int *p = buf;
    if (buf[0] == k) { ++p; }
    return (int)(p - buf);
}
