#include <cerastes.h>

int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef _Pragma
    return 2;
#else
    return 1;
#endif
}
