#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[({ int q = 3; for (int i = 0; i < 300000; ++i) {} q; }) > 2 ? 3 : n++])0)[0][0]);
  return n;
}
int main() { return f(1); }
