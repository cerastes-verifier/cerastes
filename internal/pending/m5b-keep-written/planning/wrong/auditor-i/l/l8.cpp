#include <type_traits>
#include <cassert>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_CHECK([](int m) { return m == 1; }(n));
  return n;
}
int main() { return f(1); }
