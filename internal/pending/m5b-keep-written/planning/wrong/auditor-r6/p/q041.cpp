#include <cerastes.h>
#include <stdint.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr int64_t m = INT64_C(5); constexpr uint64_t k = UINT64_C(7); constexpr uint32_t j = UINT32_MAX; return (int)m + (int)k;
}
int main() { return f(1); }
