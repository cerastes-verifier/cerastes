#include <cerastes.h>
struct S { int a; int b[8]; };

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  typedef __typeof__(((int (*)[n++])0)[0][0]) T; T v = 0; (void)v;
  return n;
}
int main(void) { return f(1); }
