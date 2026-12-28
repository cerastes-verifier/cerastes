#include <cerastes.h>
#include <limits.h>
#undef INT_MAX
#define INT_MAX 5
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return UINT_MAX != 11u;
}
