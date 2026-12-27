#include <cerastes.h>
unsigned long long bswap64(unsigned long long x)
    CERASTES_ENSURES(r, r == (((x >> 0) & 255ull) << 56) + (((x >> 8) & 255ull) << 48) + (((x >> 16) & 255ull) << 40) + (((x >> 24) & 255ull) << 32) + (((x >> 32) & 255ull) << 24) + (((x >> 40) & 255ull) << 16) + (((x >> 48) & 255ull) << 8) + (((x >> 56) & 255ull) << 0));
unsigned long long f_const(void)
    CERASTES_ENSURES(r, r == 0x0807060504030201ull)
{
  return bswap64(0x0102030405060708ull);
}
unsigned long long low_byte_to_top(unsigned long long x)
    CERASTES_REQUIRES(x <= 255ull)
    CERASTES_ENSURES(r, r == x << 56)
{
  return bswap64(x);
}
