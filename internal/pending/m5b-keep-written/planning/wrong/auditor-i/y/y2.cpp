#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[({ int q = 3; if (!__builtin_is_constant_evaluated()) n++; for (int i = 0; i < 1000000; ++i) { q = 3; q = 3; } q; })])0)[0][0]);
  return n;
}
int main() { return f(1); }
