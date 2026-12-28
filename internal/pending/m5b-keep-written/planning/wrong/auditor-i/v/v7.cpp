#include <numeric>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  const unsigned long k = sizeof(int[std::accumulate(big, big + 300000, 1)]); return (int)k - 3;
}
int main() { return f(1); }
