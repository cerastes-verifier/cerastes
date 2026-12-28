#include <cerastes.h>
#include <float.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return __BOOL_WIDTH__ == 8;
}
