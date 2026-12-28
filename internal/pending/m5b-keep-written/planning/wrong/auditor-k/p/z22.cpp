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
  (void)sizeof(char[(-7 / 2 == -3 && -7 % 2 == -1 && (-8 >> 1) == -4) ? 3 : 4]);
  return n;
}
int main() { return f(1); }
