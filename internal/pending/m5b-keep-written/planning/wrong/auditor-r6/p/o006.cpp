#include <cerastes.h>
using I = int;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int a[2] = {I(), 4}; return a[0];
}
int main() { return f(1); }
