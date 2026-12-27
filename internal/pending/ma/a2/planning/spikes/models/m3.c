#include <cerastes.h>
// outputs of a block that are locals declared outside a loop, written in every iteration; an in-out whose value the invariant names
void blk_tsc(unsigned *o_lo CERASTES_MUST_INIT, unsigned *o_hi CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*o_lo) && cerastes_owns(*o_hi))
    CERASTES_ENSURES(cerastes_owns(*o_lo) && cerastes_owns(*o_hi));
// "incl %0" : "+r"(k)
void blk_inc(int k_pre, int *o_k CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*o_k) && k_pre < 1000)
    CERASTES_ENSURES(cerastes_owns(*o_k) && *o_k == k_pre + 1);

int count(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(res, res == n)
{
    unsigned lo;
    unsigned hi;
    int k = 0;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n && k == i)
    CERASTES_DECREASES(n - i)
    while (i < n) {
        blk_tsc(&lo, &hi);
        blk_inc(k, &k);
        i++;
    }
    return k;
}
