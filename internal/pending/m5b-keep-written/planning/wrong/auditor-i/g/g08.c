#include <cerastes.h>
struct S { int a; int b[8]; };

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int x = _Generic((int (*)[n++])0, default: 1); (void)x;
  return n;
}
int main(void) { return f(1); }
