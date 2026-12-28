#include <numeric>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  const bool b = noexcept(((int (*)[std::is_constant_evaluated() ? std::accumulate(big, big + 300000, 1) : 2])0)[0][0]); return b ? 1 : 2;
}
int main() { return f(1); }
