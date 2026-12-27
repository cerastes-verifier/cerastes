#include <cerastes.h>
#include <algorithm>
#include <array>
#include <numeric>
enum E : int { kN = 4 };
constexpr int kM = 3;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  const int k = 2;
  int a[k + 1] = {1, 2, 3};
  int b[kM] = {};
  CERASTES_CHECK(a[0] == 1 && b[0] == 0);
  static_assert(sizeof(int[k]) == 2 * sizeof(int));
  CERASTES_CHECK(sizeof(int[k + kM]) == 20);
  return n;
}
int main() { return f(1); }
