#include <cerastes.h>
#include <limits.h>
#include <stdint.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  uint32_t u = UINT32_MAX; int lo = INT_MIN + 1; switch (n) { case 1: return u > 5u && lo < 0 ? 1 : 0; case 'a': return 2; default: return 3; }
}
int main(void) { return f(1) == 1 ? 0 : 1; }
