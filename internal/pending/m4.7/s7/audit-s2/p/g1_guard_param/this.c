#include <cerastes.h>
#include <stddef.h>
void grab(int **pp, int c)
    CERASTES_REQUIRES(cerastes_owns(*pp) && (c == 0 || (*pp != NULL && cerastes_owns(**pp))))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp != NULL && cerastes_owns(**pp) && *pp == cerastes_old(*pp));
int f(int *q)
    CERASTES_REQUIRES(q != NULL && cerastes_live(q))
    CERASTES_ENSURES(cerastes_live(q))
{
    static int s;
    int *p = q;
    grab(&p, 0);
    s = 3;
    *p = 5;
    CERASTES_CHECK(s == 3);
    return s;
}
