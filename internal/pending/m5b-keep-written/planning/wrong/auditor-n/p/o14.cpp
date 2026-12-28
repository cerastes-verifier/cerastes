#include <cerastes.h>
#include <string_view>
#include <cstdint>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 205)
{
  std::uint8_t b = 200; std::int64_t k = INT64_C(5); return b + (int)k;
}
int main() { return f(1) == 205 ? 0 : 1; }
