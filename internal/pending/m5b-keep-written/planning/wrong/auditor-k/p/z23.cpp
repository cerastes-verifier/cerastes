#include <string_view>
#include <algorithm>
#include <numeric>
#include <climits>
#include <cerastes.h>
constexpr char big[300000] {};
constexpr int kM = INT_MIN;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(char[kM % -1 + 3]);
  return n;
}
int main() { return f(1); }
