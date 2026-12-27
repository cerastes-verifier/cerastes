#include <cerastes.h>
struct S { int a; int b[8]; };

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[({ int q = 3; q; }) + 0 * n++])0)[0][0]);
  return n;
}
int main(void) { return f(1); }
