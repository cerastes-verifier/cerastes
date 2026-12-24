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
struct c { char a[2]; int b[2][2]; };
struct c *w1(void) CERASTES_ENSURES(1 == 1) { static struct c a[3]; return &a[1]; }
