#include <cerastes.h>
typedef unsigned long BN_ULONG;
/* wrong twin of m4e: the callee consumes rp; the caller writes afterwards */
void blk1(BN_ULONG *rp, int n_pre, int *o_n CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*o_n) && n_pre > 0 && cerastes_owns_range(rp, n_pre))
    CERASTES_ENSURES(cerastes_owns(*o_n));

void f(BN_ULONG *rp, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns_range(rp, n))
    CERASTES_ENSURES(cerastes_owns_range(rp, n))
{
    int k = n;
    blk1(rp, n, &k);
    rp[0] = 1;
}
