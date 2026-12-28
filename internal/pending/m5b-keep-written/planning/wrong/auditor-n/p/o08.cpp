#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 7)
{
  int a[2][3] = {{1, 2, 3}, {4, 5, 6}}; return a[1][2] + a[0][0];
}
int main() { return f(1) == 7 ? 0 : 1; }
