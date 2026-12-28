#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int a[3][2] = {
    {},
    {},
    {}}; return a[1][0];
}
int main() { return f(1); }
