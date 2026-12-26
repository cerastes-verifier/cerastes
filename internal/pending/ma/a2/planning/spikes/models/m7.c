#include <cerastes.h>
typedef unsigned long BN_ULONG;
// The other reading of an output that is a plain variable: the variable takes any value of its type, then one call whose
// postcondition speaks about the new values, all by value (no address, no cell).
BN_ULONG any_ul(void)
    CERASTES_ENSURES(res, res >= 0);
// CERASTES_ASM_ENSURES(r == a)  __asm__("" : "=r"(r) : "0"(a));
void blk_vb(BN_ULONG a, BN_ULONG r_new)
    CERASTES_ENSURES(r_new == a);
// "mulq %3" : "=a"(low), "=d"(high) : "a"(word), "m"(a)
void blk_mul(BN_ULONG word, BN_ULONG a, BN_ULONG low_new, BN_ULONG high_new)
    CERASTES_ENSURES(((unsigned __int128)high_new << 64) + low_new == (unsigned __int128)word * a);
// "incl %0" : "+r"(k), with CERASTES_ASM_REQUIRES(k < 1000) CERASTES_ASM_ENSURES(k == cerastes_old(k) + 1)
void blk_inc(BN_ULONG k_pre, BN_ULONG k_new)
    CERASTES_REQUIRES(k_pre < 1000)
    CERASTES_ENSURES(k_new == k_pre + 1);

BN_ULONG value_barrier(BN_ULONG a)
    CERASTES_ENSURES(res, res == a)
{
    BN_ULONG r;
    r = any_ul();
    blk_vb(a, r);
    return r;
}
BN_ULONG mul_hi(BN_ULONG a, BN_ULONG w)
    CERASTES_ENSURES(res, res == (BN_ULONG)(((unsigned __int128)a * w) >> 64))
{
    BN_ULONG high;
    BN_ULONG low;
    low = any_ul();
    high = any_ul();
    blk_mul(w, a, low, high);
    return high;
}
BN_ULONG count(BN_ULONG n)
    CERASTES_REQUIRES(n <= 100)
    CERASTES_ENSURES(res, res == n)
{
    BN_ULONG k = 0;
    BN_ULONG i = 0;
    CERASTES_INVARIANT(i <= n && k == i)
    CERASTES_DECREASES(n - i)
    while (i < n) {
        BN_ULONG k_pre = k;
        k = any_ul();
        blk_inc(k_pre, k);
        i++;
    }
    return k;
}
