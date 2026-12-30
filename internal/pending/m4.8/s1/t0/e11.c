#include <cerastes.h>
void f(int *p, int *q, int c)
    CERASTES_REQUIRES(cerastes_owns(*p) && (c == 0 || cerastes_owns(*q)))
    CERASTES_ENSURES(cerastes_owns(*p) && (c != 0 || cerastes_owns(*q)))
{
    (void)p;
    (void)q;
    (void)c;
}
