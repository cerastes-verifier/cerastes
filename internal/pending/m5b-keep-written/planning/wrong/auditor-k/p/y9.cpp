#include <string_view>
#include <algorithm>
#include <numeric>
#include <climits>
#include <cerastes.h>
constexpr char big[300000] {};
struct P { char x; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  P p {(std::size_t)((std::string_view("a").compare("c") < -1 ? 3 : n++) + std::accumulate(big, big + 300000, 0) * 0) + std::string_view("").find('a') * 0}; (void)p.x;
  return n;
}
int main() { return f(1); }
