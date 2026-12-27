#include <cerastes.h>
typedef unsigned long BN_ULONG;
// the other design: the outputs come back as one structure, no local's address is taken
struct lohi { BN_ULONG lo; BN_ULONG hi; };
struct lohi blk_mul_s(BN_ULONG word, BN_ULONG a)
    CERASTES_ENSURES(res, ((unsigned __int128)res.hi << 64) + res.lo == (unsigned __int128)word * a);

BN_ULONG mul_hi(BN_ULONG a, BN_ULONG w)
    CERASTES_ENSURES(res, res == (BN_ULONG)(((unsigned __int128)a * w) >> 64))
{
    BN_ULONG high;
    BN_ULONG low;
    struct lohi t = blk_mul_s(w, a);
    low = t.lo;
    high = t.hi;
    return high;
}
