#include <cerastes.h>
#undef __SHRT_MAX__
#define __SHRT_MAX__ 5
#include <limits.h>
int main(void)
    CERASTES_ENSURES(r, r == 5)
{
    return SHRT_MAX;
}
