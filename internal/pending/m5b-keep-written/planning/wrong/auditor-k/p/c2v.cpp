#include <string_view>
#include <algorithm>
#include <numeric>
#include <cerastes.h>
constexpr char big[300000] {};
#include <vector>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[(std::vector<int>{1,2,3}.capacity() == 3 ? 3 : n++) + std::accumulate(big, big + 300000, 0) * 0 + (int)std::string_view("").find('a') * 0])0)[0][0]);
  return n;
}
int main() { return f(1); }
