#include <cerastes.h>
template<typename T> T zero() { return T{}; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return zero<int>();
}
int main() { return f(1); }
