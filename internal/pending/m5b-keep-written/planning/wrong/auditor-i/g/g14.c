#include <cerastes.h>
struct S { int a; int b[8]; };
int g(int k, int a[k++]) CERASTES_REQUIRES(k == 1) CERASTES_ENSURES(r, r == 1) { (void)a; return k; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  n = g(n, 0);
  return n;
}
int main(void) { return f(1); }
