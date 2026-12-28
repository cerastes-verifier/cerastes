#include <numeric>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  const int k = std::accumulate(big, big + 300000, 1); return k;
}
int main() { return f(1); }
