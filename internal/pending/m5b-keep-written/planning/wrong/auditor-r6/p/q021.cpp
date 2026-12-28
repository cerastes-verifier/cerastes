#include <cerastes.h>
#define INIT {1, {}}
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int a[2] = INIT; return a[0];
}
int main() { return f(1); }
