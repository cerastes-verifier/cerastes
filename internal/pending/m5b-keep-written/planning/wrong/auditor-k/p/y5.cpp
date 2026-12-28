#include <string_view>
#include <algorithm>
#include <numeric>
#include <climits>
#include <cerastes.h>
constexpr char big[300000] {};
const int gk = (std::string_view("a").compare("c") < -1 ? 1 : 2) + std::accumulate(big, big + 300000, 0) * 0 + (int)std::string_view("").find('a') * 0;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  n = gk;
  return n;
}
int main() { return f(1); }
