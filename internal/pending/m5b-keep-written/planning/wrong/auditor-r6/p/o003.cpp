#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int a[3] = {
    1,
    {},
    3
  }; return a[1];
}
int main() { return f(1); }
