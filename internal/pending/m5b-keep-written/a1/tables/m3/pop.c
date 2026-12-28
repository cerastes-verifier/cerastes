#include <cerastes.h>

#define N 1
#pragma push_macro("N")
#define N 2
#undef N
#pragma pop_macro("N")

int f(void) CERASTES_ENSURES(r, r == 2)
{
    return N;
}
