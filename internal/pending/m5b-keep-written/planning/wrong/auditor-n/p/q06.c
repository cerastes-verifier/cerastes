#include <cerastes.h>
#include <assert.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 4)
{
  static_assert(sizeof(long) == 8, "LP64"); assert(n == 1); const int k = 3; return k + n;
}
int main(void) { return f(1) == 4 ? 0 : 1; }
