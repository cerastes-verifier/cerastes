#include <immintrin.h>
#include <cerastes.h>
extern "C" {
__inline constexpr unsigned char _addcarry_u64(unsigned char c, unsigned long long a, unsigned long long b, unsigned long long *out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(r, cerastes_owns(*out) && r <= 1 &&
        ((unsigned __int128)r << 64) + *out == (unsigned __int128)a + b + (c != 0 ? 1 : 0));
}
unsigned long long sum(unsigned long long a, unsigned long long b)
    CERASTES_REQUIRES(a <= 1000 && b <= 1000)
    CERASTES_ENSURES(r, r == a + b)
{
  unsigned long long out = 0;
  (void)_addcarry_u64(0, a, b, &out);
  return out;
}
