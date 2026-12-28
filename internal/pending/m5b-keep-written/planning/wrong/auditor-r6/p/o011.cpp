#include <cerastes.h>
#include <cstdint>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  std::int32_t x = std::int32_t(); return x;
}
int main() { return f(1); }
