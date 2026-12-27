#include <cerastes.h>
typedef unsigned long BN_ULONG;
// OpenSSL crypto/bn/asm/x86_64-gcc.c, mul_add(r, a, word, carry), each asm statement as the call it would be read as.
// "mulq %3" : "=a"(low), "=d"(high) : "a"(word), "m"(a) : "cc"
void blk_mul(BN_ULONG word, BN_ULONG a, BN_ULONG *o_low CERASTES_MUST_INIT, BN_ULONG *o_high CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*o_low) && cerastes_owns(*o_high))
    CERASTES_ENSURES(cerastes_owns(*o_low) && cerastes_owns(*o_high) &&
                     ((unsigned __int128)*o_high << 64) + *o_low == (unsigned __int128)word * a);
// "addq %2,%0; adcq %3,%1" : "+r"(carry), "+d"(high) : "a"(low), "g"(0) : "cc"   (and the same with "+m"(r))
void blk_add(BN_ULONG low, BN_ULONG x_pre, BN_ULONG high_pre, BN_ULONG *o_x CERASTES_MUST_INIT, BN_ULONG *o_high CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*o_x) && cerastes_owns(*o_high) &&
                      ((unsigned __int128)high_pre << 64) + x_pre + low <= (((unsigned __int128)18446744073709551615ull) << 64) + 18446744073709551615ull)
    CERASTES_ENSURES(cerastes_owns(*o_x) && cerastes_owns(*o_high) &&
                     ((unsigned __int128)*o_high << 64) + *o_x == ((unsigned __int128)high_pre << 64) + x_pre + low);

void mul_add_step(BN_ULONG *rp, BN_ULONG a, BN_ULONG w, BN_ULONG *c)
    CERASTES_REQUIRES(cerastes_owns(*rp) && cerastes_owns(*c))
    CERASTES_ENSURES(cerastes_owns(*rp) && cerastes_owns(*c) &&
                     ((unsigned __int128)*c << 64) + *rp == (unsigned __int128)a * w + cerastes_old(*rp) + cerastes_old(*c))
{
    BN_ULONG high;
    BN_ULONG low;
    BN_ULONG carry = *c;
    blk_mul(w, a, &low, &high);
    blk_add(low, carry, high, &carry, &high);
    blk_add(carry, *rp, high, rp, &high);
    *c = high;
}
