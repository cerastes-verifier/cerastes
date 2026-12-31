#include <cerastes.h>
#include <stddef.h>
void g(const int *p, const int *q)
    CERASTES_REQUIRES(p == NULL && q == NULL)
    CERASTES_ENSURES(!(p <= q))
{
}
