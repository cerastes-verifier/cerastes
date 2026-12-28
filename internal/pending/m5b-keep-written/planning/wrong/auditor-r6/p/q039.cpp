#include <cerastes.h>
#include <stdint.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int64_t m = INT64_MAX; uint8_t k = UINT8_MAX; int32_t j = INT32_MIN; size_t s = SIZE_MAX; return m > 0 && k > 0 && j < 0 && s > 0;
}
int main() { return f(1); }
