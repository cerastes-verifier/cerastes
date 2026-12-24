#include <cerastes.h>
#include <stddef.h>
[[cerastes::pure]] int sum(int n) CERASTES_REQUIRES(0 <= n && n < 100) CERASTES_ENSURES(r, true) CERASTES_DECREASES(n) { return n == 0 ? 0 : 1 + sum(n - 1); }
int main(void)
{
    int x = 3;
    CERASTES_CHECK(sum(x) == sum(x));
    return x - 3;
}
