#include <cerastes.h>
template<int K> int k() { constexpr int m = K; return m; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return k<3>();
}
int main() { return f(1); }
