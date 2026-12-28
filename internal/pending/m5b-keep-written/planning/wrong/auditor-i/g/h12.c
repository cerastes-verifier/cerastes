#include <cerastes.h>
struct S { int a; int b[8]; };

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int x = __builtin_constant_p(((int (*)[n++])0)[0][0]) ? 1 : 1; (void)x;
  return n;
}
int main(void) { return f(1); }
