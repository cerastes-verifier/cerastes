#include <cerastes.h>
#define JOIN(a, b) a##b
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr int a[2] = {JOIN(1, 0), JOIN(2, u)}; return a[0];
}
int main() { return f(1); }
