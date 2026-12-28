#include <cerastes.h>
#include <stdatomic.h>
#define S(x) #x
#define XS(x) S(x)
int main(void)
    CERASTES_ENSURES(r, r == 2)
{
#if ATOMIC_CHAR8_T_LOCK_FREE == 2
    return 1;
#else
    return 2;
#endif
}
