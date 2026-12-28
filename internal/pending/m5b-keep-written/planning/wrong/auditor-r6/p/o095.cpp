#include <cerastes.h>
constexpr int k = 0;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr int m = k; return m;
}
int main() { return f(1); }
