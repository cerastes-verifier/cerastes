#include <numeric>
#include <string_view>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int x = (int)sizeof(((int (*)[std::accumulate(big, big + 300000, 3)])0)[0][0]); (void)x;
  return n;
}
int main() { return f(1); }
