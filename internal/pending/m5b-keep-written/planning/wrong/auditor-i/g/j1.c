#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  typedef int T[__builtin_constant_p(n) ? n++ : 3];
  T a = {0, 0, 0};
  return n + a[0];
}
int main(void) { return f(1); }
