#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int a[2][2] = {
    {0},
    {1, 2}
  }; return a[0][0];
}
int main(void) { return f(1); }
