#include <cerastes.h>
#include <climits>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int m = INT_MAX; int k = INT_MIN; unsigned u = UINT_MAX; long l = LONG_MAX; return m > k && u > 0 && l > 0;
}
int main() { return f(1); }
