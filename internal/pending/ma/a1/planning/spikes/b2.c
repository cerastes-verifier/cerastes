#include <cerastes.h>
// the definition the encoder would synthesize for the builtin: a flat chain, no recursion
CERASTES_PURE int ctz64_def(unsigned long long x)
    CERASTES_REQUIRES(x != 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 63)
{
  return x % 2ull != 0 ? 0 : x % 4ull != 0 ? 1 : x % 8ull != 0 ? 2 : x % 16ull != 0 ? 3 : x % 32ull != 0 ? 4 : x % 64ull != 0 ? 5 : x % 128ull != 0 ? 6 : x % 256ull != 0 ? 7 : x % 512ull != 0 ? 8 : x % 1024ull != 0 ? 9 : x % 2048ull != 0 ? 10 : x % 4096ull != 0 ? 11 : x % 8192ull != 0 ? 12 : x % 16384ull != 0 ? 13 : x % 32768ull != 0 ? 14 : x % 65536ull != 0 ? 15 : x % 131072ull != 0 ? 16 : x % 262144ull != 0 ? 17 : x % 524288ull != 0 ? 18 : x % 1048576ull != 0 ? 19 : x % 2097152ull != 0 ? 20 : x % 4194304ull != 0 ? 21 : x % 8388608ull != 0 ? 22 : x % 16777216ull != 0 ? 23 : x % 33554432ull != 0 ? 24 : x % 67108864ull != 0 ? 25 : x % 134217728ull != 0 ? 26 : x % 268435456ull != 0 ? 27 : x % 536870912ull != 0 ? 28 : x % 1073741824ull != 0 ? 29 : x % 2147483648ull != 0 ? 30 : x % 4294967296ull != 0 ? 31 : x % 8589934592ull != 0 ? 32 : x % 17179869184ull != 0 ? 33 : x % 34359738368ull != 0 ? 34 : x % 68719476736ull != 0 ? 35 : x % 137438953472ull != 0 ? 36 : x % 274877906944ull != 0 ? 37 : x % 549755813888ull != 0 ? 38 : x % 1099511627776ull != 0 ? 39 : x % 2199023255552ull != 0 ? 40 : x % 4398046511104ull != 0 ? 41 : x % 8796093022208ull != 0 ? 42 : x % 17592186044416ull != 0 ? 43 : x % 35184372088832ull != 0 ? 44 : x % 70368744177664ull != 0 ? 45 : x % 140737488355328ull != 0 ? 46 : x % 281474976710656ull != 0 ? 47 : x % 562949953421312ull != 0 ? 48 : x % 1125899906842624ull != 0 ? 49 : x % 2251799813685248ull != 0 ? 50 : x % 4503599627370496ull != 0 ? 51 : x % 9007199254740992ull != 0 ? 52 : x % 18014398509481984ull != 0 ? 53 : x % 36028797018963968ull != 0 ? 54 : x % 72057594037927936ull != 0 ? 55 : x % 144115188075855872ull != 0 ? 56 : x % 288230376151711744ull != 0 ? 57 : x % 576460752303423488ull != 0 ? 58 : x % 1152921504606846976ull != 0 ? 59 : x % 2305843009213693952ull != 0 ? 60 : x % 4611686018427387904ull != 0 ? 61 : x % 9223372036854775808ull != 0 ? 62 : 63;
}
// stands for the builtin: its call yields the definition's value
int ctz64(unsigned long long x)
    CERASTES_REQUIRES(x != 0)
    CERASTES_ENSURES(r, r == ctz64_def(x));
// characterization: what a caller can prove from it
int f_char(unsigned long long x)
    CERASTES_REQUIRES(x != 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 63 && ((x >> r) & 1ull) == 1ull && x % (1ull << r) == 0)
{
  return ctz64(x);
}
// a known argument
int f_const(void)
    CERASTES_ENSURES(r, r == 3)
{
  return ctz64(8ull);
}
// curve448's use: the value shifted by its count is odd
unsigned long long odd_part(unsigned long long x)
    CERASTES_REQUIRES(x != 0)
    CERASTES_ENSURES(r, r % 2ull == 1ull)
{
  return x >> ctz64(x);
}
