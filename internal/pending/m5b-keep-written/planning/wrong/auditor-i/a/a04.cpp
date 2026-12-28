#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  const int k = __builtin_is_constant_evaluated() ? 1 : 2;
  return k;
}
int main() { return f(1); }
