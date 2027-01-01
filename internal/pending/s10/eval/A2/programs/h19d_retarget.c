#include <cerastes.h>
static int a = 0;
static int b = 0;
int retarget(int **pp)
CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_reads(b))
CERASTES_ENSURES(r, cerastes_owns(*pp) && cerastes_reads(b) && *pp == &b && r == 7)
{
    *pp = &b;
    return 7;
}
int main(void)
{
    int *p = &a;
    *p = retarget(&p);
    CERASTES_CHECK(a == 7);
    CERASTES_CHECK(b == 0);
    return 5 / (a == 7) - 5;
}
