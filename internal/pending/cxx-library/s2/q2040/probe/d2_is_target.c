#include <cerastes.h>

#define S(x) #x
#define XS(x) S(x)
int main(void)
    CERASTES_ENSURES(r, r == 2)
{
#ifdef __is_target_arch
    return 1;
#else
    return 2;
#endif
}
