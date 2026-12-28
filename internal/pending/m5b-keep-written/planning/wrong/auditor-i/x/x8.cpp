#include <cerastes.h>
enum { kE = (int)sizeof(((int (*)[({ int q = 3; for (int i = 0; i < 300000; ++i) {} q; })])0)[0][0]) };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)0;
  return n;
}
int main() { return f(1); }
