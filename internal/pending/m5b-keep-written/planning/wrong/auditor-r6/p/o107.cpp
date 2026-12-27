#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int a[] = {0, 0, 0}; int b[] = {(0), ((1)), +0, -0, -1, ~0, !0}; return a[0] + b[0];
}
int main() { return f(1); }
