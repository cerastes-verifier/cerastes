#include <cerastes.h>
typedef unsigned long BN_ULONG;
// the converse: a contract that says nothing leaves the output unknown; the caller's claim must fail
BN_ULONG any_ul(void)
    CERASTES_ENSURES(res, res >= 0);
void blk_none(BN_ULONG a, BN_ULONG r_new)
    CERASTES_ENSURES(r_new >= 0);
BN_ULONG f(BN_ULONG a)
    CERASTES_ENSURES(res, res == a)
{
    BN_ULONG r = a;
    r = any_ul();
    blk_none(a, r);
    return r;
}
