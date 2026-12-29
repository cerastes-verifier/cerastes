#include <cerastes.h>
#include <limits.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return __INCLUDE_LEVEL__ == 0;
}
