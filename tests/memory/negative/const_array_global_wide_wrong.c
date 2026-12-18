// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/const_array_global_wide.c
// Pins: the largest unsigned long long cell read back is claimed to be one less: the check fails
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
static const long long L[3] = {-5000000000LL, 0, 7};
static const unsigned short W[2] = {65535, 1};
static const short H[2] = {-32768, 32767};
static const unsigned long long B[2] = {18446744073709551615ULL, 5ULL};

int main(void)
{
  long long a = L[0];
  unsigned short b = W[0];
  short c = H[0];
  unsigned long long d = B[0];
  CERASTES_CHECK(d == 18446744073709551614ULL);  // <- here
  return (int)(a - a) + (int)(b - b) + (int)(c - c) + (int)(d - d);
}
