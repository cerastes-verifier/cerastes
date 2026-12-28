#include <cerastes.h>
static int z; int arr[4]; struct Q{int a;} q;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  z = 0; arr[0] = 0; return z;
}
int main(void) { return f(1); }
