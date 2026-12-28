#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int a[__builtin_constant_p(n) ? n++ : 3];
  a[0] = 0;
  return n + a[0];
}
int main(void) { return f(1); }
