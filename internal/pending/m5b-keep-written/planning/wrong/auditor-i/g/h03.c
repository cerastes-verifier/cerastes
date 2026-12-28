#include <cerastes.h>
struct S { int a; int b[8]; };

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  if ((int (*)[n++])0) { return 5; }
  return n;
}
int main(void) { return f(1); }
