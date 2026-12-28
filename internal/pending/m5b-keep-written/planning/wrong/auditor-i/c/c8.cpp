#include <numeric>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};
constexpr char huge[2000000] {};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  static int k = (int)sizeof(((char (*)[std::is_constant_evaluated() ? std::accumulate(big, big + 300000, 1) : 2])0)[0]); return k;
}
int main() { return f(1); }
