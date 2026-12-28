#include <cerastes.h>
int G {0};
int f(int n)
    CERASTES_REQUIRES(cerastes::reads(G))
    CERASTES_REQUIRES(n == 1 && G == 0)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[({ int q = 3; if (!__builtin_is_constant_evaluated()) G++; for (int i = 0; i < 300000; ++i) {} q; })])0)[0][0]);
  return n + G;
}
int main() { return f(1); }
