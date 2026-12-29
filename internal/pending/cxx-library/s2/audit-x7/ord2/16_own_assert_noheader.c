#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>
#ifndef assert
#define assert(c) ((void)0)
#endif
#undef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    assert(1);
    return MAX(0, 1);
}
