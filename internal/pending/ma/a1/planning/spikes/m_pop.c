#include <cerastes.h>
int popcount64(unsigned long long x)
    CERASTES_ENSURES(r, 0 <= r && r <= 64 && (unsigned long long)r == ((x >> 0) & 1ull) + ((x >> 1) & 1ull) + ((x >> 2) & 1ull) + ((x >> 3) & 1ull) + ((x >> 4) & 1ull) + ((x >> 5) & 1ull) + ((x >> 6) & 1ull) + ((x >> 7) & 1ull) + ((x >> 8) & 1ull) + ((x >> 9) & 1ull) + ((x >> 10) & 1ull) + ((x >> 11) & 1ull) + ((x >> 12) & 1ull) + ((x >> 13) & 1ull) + ((x >> 14) & 1ull) + ((x >> 15) & 1ull) + ((x >> 16) & 1ull) + ((x >> 17) & 1ull) + ((x >> 18) & 1ull) + ((x >> 19) & 1ull) + ((x >> 20) & 1ull) + ((x >> 21) & 1ull) + ((x >> 22) & 1ull) + ((x >> 23) & 1ull) + ((x >> 24) & 1ull) + ((x >> 25) & 1ull) + ((x >> 26) & 1ull) + ((x >> 27) & 1ull) + ((x >> 28) & 1ull) + ((x >> 29) & 1ull) + ((x >> 30) & 1ull) + ((x >> 31) & 1ull) + ((x >> 32) & 1ull) + ((x >> 33) & 1ull) + ((x >> 34) & 1ull) + ((x >> 35) & 1ull) + ((x >> 36) & 1ull) + ((x >> 37) & 1ull) + ((x >> 38) & 1ull) + ((x >> 39) & 1ull) + ((x >> 40) & 1ull) + ((x >> 41) & 1ull) + ((x >> 42) & 1ull) + ((x >> 43) & 1ull) + ((x >> 44) & 1ull) + ((x >> 45) & 1ull) + ((x >> 46) & 1ull) + ((x >> 47) & 1ull) + ((x >> 48) & 1ull) + ((x >> 49) & 1ull) + ((x >> 50) & 1ull) + ((x >> 51) & 1ull) + ((x >> 52) & 1ull) + ((x >> 53) & 1ull) + ((x >> 54) & 1ull) + ((x >> 55) & 1ull) + ((x >> 56) & 1ull) + ((x >> 57) & 1ull) + ((x >> 58) & 1ull) + ((x >> 59) & 1ull) + ((x >> 60) & 1ull) + ((x >> 61) & 1ull) + ((x >> 62) & 1ull) + ((x >> 63) & 1ull));
int f_const(void)
    CERASTES_ENSURES(r, r == 8)
{
  return popcount64(255ull);
}
int f_zero(unsigned long long x)
    CERASTES_REQUIRES(x == 0)
    CERASTES_ENSURES(r, r == 0)
{
  return popcount64(x);
}
