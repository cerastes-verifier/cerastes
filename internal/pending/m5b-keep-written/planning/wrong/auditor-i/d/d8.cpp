#include <numeric>
#include <type_traits>
#include <utility>
#include <cerastes.h>
constexpr char big[300000] {};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  for (__typeof__(((int (*)[std::is_constant_evaluated() ? std::accumulate(big, big + 300000, 1) : n++])0)[0][0]) i = 0; i < 1; ++i) CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_DECREASES(1 - i) {} return n;
}
int main() { return f(1); }
