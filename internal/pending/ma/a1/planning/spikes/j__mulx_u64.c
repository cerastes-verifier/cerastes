#include <immintrin.h>
#include <cerastes.h>
unsigned long long f(unsigned long long x)
{
  unsigned long long o = 0;
  return (unsigned long long)_mulx_u64(x, x, &o) + o;
}
