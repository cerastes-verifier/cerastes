#include <cerastes.h>
constexpr int kLen = 4;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int a[kLen] = {}; int b[2 * kLen] = {0}; return a[0] + b[0];
}
int main() { return f(1); }
