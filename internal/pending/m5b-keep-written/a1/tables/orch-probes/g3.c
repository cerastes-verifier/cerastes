#include <cerastes.h>
int f(int n)
    CERASTES_ENSURES(r, r == 2)
{
    return _Generic(n, int: 2, default: 1);
}
