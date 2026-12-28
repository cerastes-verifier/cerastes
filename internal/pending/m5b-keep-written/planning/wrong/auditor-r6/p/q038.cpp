#include <cerastes.h>
#include <climits>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  unsigned m = UINT_MAX; long k = LONG_MIN; unsigned long j = ULONG_MAX; return m > 0;
}
int main() { return f(1); }
