#include <cerastes.h>
#include <stddef.h>

double * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
double *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static double s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
