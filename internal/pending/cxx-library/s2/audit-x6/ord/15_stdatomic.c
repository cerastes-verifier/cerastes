#include <cerastes.h>
#include <stdatomic.h>
#if ATOMIC_INT_LOCK_FREE != 2
#error "atomics"
#endif
#ifndef __STDC_NO_ATOMICS__
#define HAVE_ATOMICS 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return HAVE_ATOMICS;
}
