// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: element types beyond int: long long {-5000000000, 0, 7}, unsigned short {65535, 1}, short {-32768, 32767}, unsigned long long {18446744073709551615, 5}; each read into a local of its type and checked
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: verifies in both modes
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
  CERASTES_CHECK(a == -5000000000LL && L[2] == 7);
  CERASTES_CHECK(b == 65535 && W[1] == 1);
  CERASTES_CHECK(c == -32768 && H[1] == 32767);
  CERASTES_CHECK(d == 18446744073709551615ULL && B[1] == 5);
  return (int)(a - a) + (int)(b - b) + (int)(c - c) + (int)(d - d);
}
