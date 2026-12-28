#include <string_view>
#include <algorithm>
#include <numeric>
#include <cerastes.h>
constexpr char big[300000] {};
using std::is_constant_evaluated;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[(!is_constant_evaluated() ? n++ : 3) + std::accumulate(big, big + 300000, 0) * 0 + (int)std::string_view("").find('a') * 0])0)[0][0]);
  return n;
}
int main() { return f(1); }
