#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(int[({ int q = 3; if (!__builtin_is_constant_evaluated()) n++; for (int i = 0; i < 300000; ++i) {} q; })]);
  return n;
}
int main() { return f(1); }
