#include <cerastes.h>
#include <stdint.h>
#include <limits.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int32_t a = INT32_MAX; uint8_t b = UINT8_MAX; int c = CHAR_BIT; long d = LONG_MIN; int8_t e = INT8_MIN; return a > 0 && b > 0 && c > 0 && d < 0 && e < 0;
}
int main(void) { return f(1); }
