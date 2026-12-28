#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  if (__builtin_constant_p(n)) return 2;
  return 1;
}
int main() { return f(1); }
