#include <cerastes.h>
static const int LK[2] = {1, 2};
typedef unsigned long BN_ULONG;
/* wrong: the caller only borrowed rp for reading and gives it away as owned */
void blk2(BN_ULONG *rp, const BN_ULONG *ap, int n, BN_ULONG *o_ret CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*o_ret) && n > 0 && cerastes_owns_range(rp, n) && cerastes_reads_range(ap, n))
    CERASTES_ENSURES(cerastes_owns(*o_ret) && cerastes_owns_range(rp, n) && cerastes_reads_range(ap, n));

BN_ULONG f(BN_ULONG *rp, const BN_ULONG *ap, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_reads_range(rp, n) && cerastes_reads_range(ap, n))
    CERASTES_ENSURES(res, cerastes_reads_range(rp, n) && cerastes_reads_range(ap, n))
{
  int lc = LK[0]; (void)lc;

    BN_ULONG ret;
    blk2(rp, ap, n, &ret);
    return ret;
}
