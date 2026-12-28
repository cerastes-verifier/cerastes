#include <numeric>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};
constexpr char huge[2000000] {};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  char a[std::is_constant_evaluated() ? std::accumulate(big, big + 300000, 1) : 2]; a[0] = 0; return (int)sizeof(a) + a[0];
}
int main() { return f(1); }
