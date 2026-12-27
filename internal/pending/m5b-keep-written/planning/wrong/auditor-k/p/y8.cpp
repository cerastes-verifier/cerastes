#include <string_view>
#include <algorithm>
#include <numeric>
#include <climits>
#include <cerastes.h>
constexpr char big[300000] {};

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  char c[1] = {(std::size_t)((std::string_view("a").compare("c") < -1 ? 3 : n++) + std::accumulate(big, big + 300000, 0) * 0) + std::string_view("").find('a') * 0}; (void)c[0];
  return n;
}
int main() { return f(1); }
