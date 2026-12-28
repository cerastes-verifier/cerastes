#include <cerastes.h>
template<int K> int k() { int a[K] = {}; return a[0]; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return k<3>();
}
int main() { return f(1); }
