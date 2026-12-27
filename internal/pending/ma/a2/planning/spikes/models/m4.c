#include <cerastes.h>
typedef unsigned long BN_ULONG;
// OpenSSL bn_add_words: one asm statement with a loop inside,
//   : "+c"(n), "+a"(ret), "+r"(i) : "r"(rp), "r"(ap), "r"(bp) : "cc", "memory"
// read as a call: the inputs and the values before by value, each output by its place, the footprint as the contract states it.
void blk_addw(BN_ULONG *rp, const BN_ULONG *ap, const BN_ULONG *bp, int n_pre, BN_ULONG ret_pre, unsigned long i_pre,
              int *o_n CERASTES_MUST_INIT, BN_ULONG *o_ret CERASTES_MUST_INIT, unsigned long *o_i CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*o_n) && cerastes_owns(*o_ret) && cerastes_owns(*o_i) && n_pre > 0 && i_pre == 0 &&
                      cerastes_owns_range(rp, n_pre) && cerastes_reads_range(ap, n_pre) && cerastes_reads_range(bp, n_pre))
    CERASTES_ENSURES(cerastes_owns(*o_n) && cerastes_owns(*o_ret) && cerastes_owns(*o_i) &&
                     cerastes_owns_range(rp, n_pre) && cerastes_reads_range(ap, n_pre) && cerastes_reads_range(bp, n_pre) &&
                     (*o_ret == 0 || *o_ret == 18446744073709551615ul));

BN_ULONG bn_add_words(BN_ULONG *rp, const BN_ULONG *ap, const BN_ULONG *bp, int n)
    CERASTES_REQUIRES(n <= 0 || (cerastes_owns_range(rp, n) && cerastes_reads_range(ap, n) && cerastes_reads_range(bp, n)))
    CERASTES_ENSURES(res, (n <= 0 || (cerastes_owns_range(rp, n) && cerastes_reads_range(ap, n) && cerastes_reads_range(bp, n))) && res <= 1)
{
    BN_ULONG ret = 0;
    unsigned long i = 0;
    int n0 = n;
    if (n <= 0) {
        return 0;
    }
    blk_addw(rp, ap, bp, n, ret, i, &n, &ret, &i);
    return ret & 1;
}
