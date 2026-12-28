#include <cerastes.h>
#include <cstdint>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  std::int64_t m = INT64_C(5); std::uint64_t k = UINT64_C(7); return (int)m + (int)k;
}
int main() { return f(1); }
