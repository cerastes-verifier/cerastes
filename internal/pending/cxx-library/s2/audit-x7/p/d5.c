#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#define ID(x) x
#define X _LIMITS_H___
#if ID(defined(X))
#define V 2
#else
#define V 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return V;
}
