#include <numeric>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};
const int X = (int)sizeof(((int (*)[3])0)[0][0]) - 3 * (std::is_constant_evaluated() ? std::accumulate(big, big + 300000, 1) : 2) ;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  return X;
}
int main() { return f(1); }
