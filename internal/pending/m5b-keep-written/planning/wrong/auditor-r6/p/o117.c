#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int a[4] = {[2] = 5}; int b[4] = {0}; int c[2] = {}; return a[2] + b[0] + c[0];
}
int main(void) { return f(1); }
