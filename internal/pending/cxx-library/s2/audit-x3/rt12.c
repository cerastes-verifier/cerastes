#include <cerastes.h>
#include <stdatomic.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if ATOMIC_CHAR8_T_LOCK_FREE == 2
    return 2;
#else
    return 1;
#endif
}
