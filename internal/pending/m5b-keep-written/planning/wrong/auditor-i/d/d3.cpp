#include <numeric>
#include <type_traits>
#include <utility>
#include <cerastes.h>
constexpr char big[300000] {};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((char (*)[__builtin_constant_p(n) ? n++ : std::accumulate(big, big + 300000, 1)])0)[0][0]); return n;
}
int main() { return f(1); }
