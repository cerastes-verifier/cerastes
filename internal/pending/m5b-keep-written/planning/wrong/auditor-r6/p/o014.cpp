#include <cerastes.h>
template<typename T> T zero() { T x = T(); return x; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return zero<int>();
}
int main() { return f(1); }
