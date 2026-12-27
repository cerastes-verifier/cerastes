#include <cerastes.h>
// stands for __builtin_ffs(int): 0 for 0, else one more than the index of the lowest bit set in the two's complement pattern
int ffs32(int x)
    CERASTES_ENSURES(r, 0 <= r && r <= 32 &&
        (x == 0 ? r == 0
                : r >= 1 && (((x < 0 ? (long long)x + 4294967296LL : (long long)x) >> (r - 1)) & 1LL) == 1LL &&
                  (x < 0 ? (long long)x + 4294967296LL : (long long)x) % (1LL << (r - 1)) == 0));
// OpenSSL's packet_inline.h: idx = __builtin_ffs(pkt->nsubs) - 1
int lowest_index(int nsubs)
    CERASTES_REQUIRES(nsubs != 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 31)
{
  return ffs32(nsubs) - 1;
}
int f_const(void)
    CERASTES_ENSURES(r, r == 3)
{
  return ffs32(12);
}
