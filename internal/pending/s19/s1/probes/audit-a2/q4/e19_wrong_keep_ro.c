#include <cerastes.h>
static const int LK[2] = {1, 2};
typedef unsigned long BN_ULONG;
/* wrong twin of m4f: the callee does not give rp back; the caller then writes it */
void blk2(BN_ULONG *rp, const BN_ULONG *ap, int n, BN_ULONG *o_ret CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*o_ret) && n > 0 && cerastes_owns_range(rp, n) && cerastes_reads_range(ap, n))
    CERASTES_ENSURES(cerastes_owns(*o_ret) && cerastes_reads_range(ap, n));

BN_ULONG f(BN_ULONG *rp, const BN_ULONG *ap, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns_range(rp, n) && cerastes_reads_range(ap, n))
    CERASTES_ENSURES(res, cerastes_owns_range(rp, n) && cerastes_reads_range(ap, n))
{
  int lc = LK[0]; (void)lc;

    BN_ULONG ret;
    blk2(rp, ap, n, &ret);
    rp[0] = 1;
    return ret;
}
