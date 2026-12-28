#include <numeric>
#include <type_traits>
#include <utility>
#include <cerastes.h>
constexpr char big[300000] {};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  return static_cast<__typeof__(((int (*)[std::is_constant_evaluated() ? std::accumulate(big, big + 300000, 1) : n++])0)[0][0])>(n);
}
int main() { return f(1); }
