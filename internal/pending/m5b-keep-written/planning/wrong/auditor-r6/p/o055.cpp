#include <cerastes.h>
#include <cstdint>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  std::int64_t m = INT64_MAX; std::uint8_t k = UINT8_MAX; std::int32_t j = INT32_MIN; std::size_t s = SIZE_MAX; return m > 0 && k > 0 && j < 0 && s > 0;
}
int main() { return f(1); }
