#include <cerastes.h>
typedef unsigned long BN_ULONG;
// one read range and one place by address
void blkr(const BN_ULONG *ap, int n, BN_ULONG *o_ret CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*o_ret) && n > 0 && cerastes_reads_range(ap, n))
    CERASTES_ENSURES(cerastes_owns(*o_ret) && cerastes_reads_range(ap, n) && *o_ret <= 1);

BN_ULONG f(const BN_ULONG *ap, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_reads_range(ap, n))
    CERASTES_ENSURES(res, cerastes_reads_range(ap, n) && res <= 1)
{
    BN_ULONG ret;
    blkr(ap, n, &ret);
    return ret;
}
