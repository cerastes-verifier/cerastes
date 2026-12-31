// bench-expect c23: verified ; verified, runs clean
// bench-expect c++20: verified ; verified, runs clean
// bench-witness: none
#include <cerastes.h>
#include <stdlib.h>

int next(int v)
CERASTES_REQUIRES(v >= 0 && v < 100)
CERASTES_ENSURES(r, r == v + 1)
{
    return v + 1;
}

int main(void)
{
    int *p = (int *)malloc(sizeof(int));
    if (p == NULL)
    {
        return 0;
    }
    *p = 41;
    int r = next(*p);
    free(p);
    CERASTES_CHECK(r == 42);
    return 0;
}
