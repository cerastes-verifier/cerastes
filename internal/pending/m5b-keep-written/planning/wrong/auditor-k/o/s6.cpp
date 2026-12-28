#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int a[4] = {1, 2, 3, 4};
  int b[sizeof(a) / sizeof(a[0])] = {};
  b[0] = 1;
  return n;
}
int main() { return f(1); }
