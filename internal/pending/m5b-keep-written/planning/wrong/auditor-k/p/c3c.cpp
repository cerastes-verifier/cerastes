#include <string_view>
#include <algorithm>
#include <numeric>
#include <cerastes.h>
constexpr char big[300000] {};
constexpr int operator""_x(unsigned long long i) { return std::max(++i * 10, ++i) == 20; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[(1_x ? 3 : n++) + std::accumulate(big, big + 300000, 0) * 0 + (int)std::string_view("").find('a') * 0])0)[0][0]);
  return n;
}
int main() { return f(1); }
