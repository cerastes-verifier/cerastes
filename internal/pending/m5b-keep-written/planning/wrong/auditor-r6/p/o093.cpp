#include <cerastes.h>
struct S { static constexpr int k = 5; int v; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return S::k;
}
int main() { return f(1); }
