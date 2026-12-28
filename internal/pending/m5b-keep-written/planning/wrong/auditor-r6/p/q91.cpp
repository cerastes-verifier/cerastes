#include <cerastes.h>
#define INIT {}
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  int a[3] = INIT; return a[0];
}
int main() { return f(1); }
