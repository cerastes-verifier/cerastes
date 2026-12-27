#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int a[2] = {int(), 4}; return a[0];
}
int main() { return f(1); }
