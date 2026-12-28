#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  long x = __cplusplus; int y = __INT_MAX__; int z = __SIZEOF_INT__; return x > 0 && y > 0 && z > 0;
}
int main() { return f(1); }
