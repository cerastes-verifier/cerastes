#include <cerastes.h>
void shift(int *dst, const int *src, int n)
CERASTES_REQUIRES(n == 2 && cerastes_owns_range(dst, n) && cerastes_reads_range(src, n))
CERASTES_ENSURES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n) && src[0] == cerastes_old(src[0]) && src[1] == cerastes_old(src[1]))
{
    dst[0] = 9;
    dst[1] = 9;
}
int main(void)
{
    int a[3] = {1, 2, 3};
    shift(a, a + 1, 2);
    CERASTES_CHECK(a[1] == 2);
    CERASTES_CHECK(0 == 1);
    return 0;
}
