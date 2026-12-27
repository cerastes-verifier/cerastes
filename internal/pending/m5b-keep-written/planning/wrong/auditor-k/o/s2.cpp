#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int a[4] = {};
  int b[sizeof(a) / sizeof(*a)] = {};
  b[0] = 1;
  return n;
}
int main() { return f(1); }
