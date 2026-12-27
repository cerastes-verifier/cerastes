#include <cerastes.h>
#define INIT {}
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int a[3] = INIT; int x = INIT; int y INIT; return a[0] + x + y;
}
int main() { return f(1); }
