#include <immintrin.h>
#include <cerastes.h>
unsigned long long sum(unsigned long long a, unsigned long long b)
{
  unsigned long long out;
  (void)_addcarry_u64(0, a, b, &out);
  return out;
}
