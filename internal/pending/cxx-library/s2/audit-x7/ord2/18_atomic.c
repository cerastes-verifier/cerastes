#include <cerastes.h>
#include <stdatomic.h>
#ifdef __STDC_NO_ATOMICS__
#error none
#endif
#if ATOMIC_INT_LOCK_FREE == 2
#define LOCKFREE 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return LOCKFREE;
}
