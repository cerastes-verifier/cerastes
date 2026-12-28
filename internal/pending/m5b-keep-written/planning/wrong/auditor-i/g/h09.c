#include <cerastes.h>
struct S { int a; int b[8]; };

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  static int k = sizeof(((int (*)[n++])0)[0][0]); (void)k;
  return n;
}
int main(void) { return f(1); }
