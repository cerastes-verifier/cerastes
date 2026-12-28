#include <numeric>
#include <string_view>
#include <type_traits>
#include <cerastes.h>
constexpr char big[300000] {};

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  static_cast<void>(static_cast<int (*)[std::is_constant_evaluated() ? std::accumulate(big, big + 300000, 3) : n++]>(nullptr));
  return n;
}
int main() { return f(1); }
