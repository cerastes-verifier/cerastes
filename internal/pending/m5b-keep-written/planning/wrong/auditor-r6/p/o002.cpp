#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int a[3][2] = {
    {1, 2},
    {},
    {5, 6}
  }; return a[1][0];
}
int main() { return f(1); }
