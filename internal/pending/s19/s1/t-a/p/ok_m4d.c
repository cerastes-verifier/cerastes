#include <cerastes.h>
typedef unsigned long BN_ULONG;
// three ranges handed on in one call, nothing by address
BN_ULONG blk3(BN_ULONG *rp, const BN_ULONG *ap, const BN_ULONG *bp, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns_range(rp, n) && cerastes_reads_range(ap, n) && cerastes_reads_range(bp, n))
    CERASTES_ENSURES(res, cerastes_owns_range(rp, n) && cerastes_reads_range(ap, n) && cerastes_reads_range(bp, n) && res <= 1);

BN_ULONG bn_add_words(BN_ULONG *rp, const BN_ULONG *ap, const BN_ULONG *bp, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns_range(rp, n) && cerastes_reads_range(ap, n) && cerastes_reads_range(bp, n))
    CERASTES_ENSURES(res, cerastes_owns_range(rp, n) && cerastes_reads_range(ap, n) && cerastes_reads_range(bp, n) && res <= 1)
{
    return blk3(rp, ap, bp, n);
}
