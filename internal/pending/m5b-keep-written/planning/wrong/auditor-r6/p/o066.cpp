#include <cerastes.h>
#define LEN 4
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int a[LEN] = {}; int b[LEN + 1] = {0}; return a[0] + b[0];
}
int main() { return f(1); }
