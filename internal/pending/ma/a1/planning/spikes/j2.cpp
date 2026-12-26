#include <immintrin.h>
#include <cerastes.h>
static __inline__ constexpr unsigned long long _pdep_u64(unsigned long long x, unsigned long long m)
    CERASTES_ENSURES(r, r <= m);
unsigned long long f(unsigned long long x)
    CERASTES_ENSURES(r, r <= 3)
{
  return _pdep_u64(x, 3ull);
}
