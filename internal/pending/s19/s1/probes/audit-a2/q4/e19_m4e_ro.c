#include <cerastes.h>
static const int LK[2] = {1, 2};
typedef unsigned long BN_ULONG;
// one range and three places by address
void blk1(BN_ULONG *rp, int n_pre, int *o_n CERASTES_MUST_INIT, BN_ULONG *o_ret CERASTES_MUST_INIT, unsigned long *o_i CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*o_n) && cerastes_owns(*o_ret) && cerastes_owns(*o_i) && n_pre > 0 && cerastes_owns_range(rp, n_pre))
    CERASTES_ENSURES(cerastes_owns(*o_n) && cerastes_owns(*o_ret) && cerastes_owns(*o_i) && cerastes_owns_range(rp, n_pre) && *o_ret <= 1);

BN_ULONG f(BN_ULONG *rp, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns_range(rp, n))
    CERASTES_ENSURES(res, cerastes_owns_range(rp, n) && res <= 1)
{
  int lc = LK[0]; (void)lc;

    BN_ULONG ret = 0;
    unsigned long i = 0;
    int k = n;
    blk1(rp, n, &k, &ret, &i);
    return ret;
}
