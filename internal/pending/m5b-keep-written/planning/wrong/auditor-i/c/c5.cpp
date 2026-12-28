#include <numeric>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};
constexpr char huge[2000000] {};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  return (int)sizeof(((char (*)[std::is_constant_evaluated() ? std::accumulate(huge, huge + 2000000, 1) : 2])0)[0]);
}
int main() { return f(1); }
