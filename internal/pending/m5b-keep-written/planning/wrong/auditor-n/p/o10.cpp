#include <cerastes.h>
constexpr int kW = 8 * sizeof(int);
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 3)
{
  constexpr int half = kW / 2; int a[half] = {}; a[15] = 3; return a[15];
}
int main() { return f(1) == 3 ? 0 : 1; }
