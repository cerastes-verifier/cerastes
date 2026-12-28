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
  (void)sizeof(((int (*)[INT_MAX + 1 < 0 ? 3 : 4])0)[0][0]);
  return n;
}
int main() { return f(1); }
