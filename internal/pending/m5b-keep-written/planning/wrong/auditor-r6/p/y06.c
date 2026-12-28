#include <cerastes.h>
#include <stdint.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 5)
{
  uint64_t k = UINT64_MAX; int64_t j = INT64_C(5); return k > 0 ? (int)j : 0;
}
int main(void) { return f(1); }
