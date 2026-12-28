#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  const int k = 0; const int m = 5; const unsigned j = 7; int a[m] = {}; return a[k] + (int)j;
}
int main() { return f(1); }
