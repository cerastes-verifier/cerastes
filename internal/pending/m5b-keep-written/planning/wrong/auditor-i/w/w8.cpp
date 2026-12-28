#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[({ int q = 3; if (!__builtin_is_constant_evaluated()) { __builtin_trap(); } for (int i = 0; i < 300000; ++i) {} q; })])0)[0][0]);
  return n;
}
int main() { return f(1); }
