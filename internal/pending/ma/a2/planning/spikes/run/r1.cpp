#include <cerastes.h>
#include "a2run.h"
#include <cstdint>
std::uint64_t swap8(std::uint64_t x, bool on)
{
    const std::uint64_t x0 = x;
    if (on)
        CERASTES_ASM_REQUIRES(x0 == x)
        CERASTES_ASM_ENSURES((x & 0xff) == (x0 >> 56) && x == WRONG(cerastes_old(x)))
        __asm__("bswapq %0" : "+r"(x));
    else
        x = 7;
    return x;
}
void lohi(std::uint64_t a, std::uint64_t b, std::uint64_t* const p)
{
    std::uint64_t lo, hi;
    CERASTES_ASM_REQUIRES(cerastes_owns(*p))
    CERASTES_ASM_ENSURES(cerastes_owns(*p) && ((static_cast<unsigned __int128>(hi) << 64) + lo) == static_cast<unsigned __int128>(a) * b)
    __asm__("mulq %3" : "=a"(lo), "=d"(hi) : "a"(a), "r"(b) : "cc");
    *p = hi;
}
int main()
{
    std::uint64_t h = 0;
    lohi(0xffffffffffffffffull, 3, &h);
    if (h != 2) return 2;
    if (swap8(1, false) != 7) return 3;
    return swap8(0x0102030405060708ull, true) == 0x0807060504030201ull ? 0 : 1;
}
