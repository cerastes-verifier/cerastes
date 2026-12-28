#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int a[2][3] = {{0}, {1, 0, 3}}; int b[2][3] = {0}; return a[0][0] + b[0][0];
}
int main(void) { return f(1); }
