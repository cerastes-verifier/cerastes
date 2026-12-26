#include <cerastes.h>
// the definition the encoder would synthesize for the builtin: a flat chain, no recursion
CERASTES_PURE int ctz32_def(unsigned x)
    CERASTES_REQUIRES(x != 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 31)
{
  return x % 2u != 0 ? 0 : x % 4u != 0 ? 1 : x % 8u != 0 ? 2 : x % 16u != 0 ? 3 : x % 32u != 0 ? 4 : x % 64u != 0 ? 5 : x % 128u != 0 ? 6 : x % 256u != 0 ? 7 : x % 512u != 0 ? 8 : x % 1024u != 0 ? 9 : x % 2048u != 0 ? 10 : x % 4096u != 0 ? 11 : x % 8192u != 0 ? 12 : x % 16384u != 0 ? 13 : x % 32768u != 0 ? 14 : x % 65536u != 0 ? 15 : x % 131072u != 0 ? 16 : x % 262144u != 0 ? 17 : x % 524288u != 0 ? 18 : x % 1048576u != 0 ? 19 : x % 2097152u != 0 ? 20 : x % 4194304u != 0 ? 21 : x % 8388608u != 0 ? 22 : x % 16777216u != 0 ? 23 : x % 33554432u != 0 ? 24 : x % 67108864u != 0 ? 25 : x % 134217728u != 0 ? 26 : x % 268435456u != 0 ? 27 : x % 536870912u != 0 ? 28 : x % 1073741824u != 0 ? 29 : x % 2147483648u != 0 ? 30 : 31;
}
// stands for the builtin: its call yields the definition's value
int ctz32(unsigned x)
    CERASTES_REQUIRES(x != 0)
    CERASTES_ENSURES(r, r == ctz32_def(x));
// characterization: what a caller can prove from it
int f_char(unsigned x)
    CERASTES_REQUIRES(x != 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 31 && ((x >> r) & 1u) == 1u && x % (1u << r) == 0)
{
  return ctz32(x);
}
// a known argument
int f_const(void)
    CERASTES_ENSURES(r, r == 3)
{
  return ctz32(8u);
}
// curve448's use: the value shifted by its count is odd
unsigned odd_part(unsigned x)
    CERASTES_REQUIRES(x != 0)
    CERASTES_ENSURES(r, r % 2u == 1u)
{
  return x >> ctz32(x);
}
