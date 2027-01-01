#include <cerastes.h>
int next(int d)
CERASTES_REQUIRES(0 <= d && d <= 3)
CERASTES_ENSURES(r, 0 <= r && r <= 1000)
CERASTES_DECREASES(d)
{
    static int n = 0;
    if (n < 0 || n > 100)
    {
        n = 0;
    }
    if (d > 0)
    {
        int v = n + next(d - 1);
        return v;
    }
    n = n + 1;
    return n;
}
int main(void)
{
    int v = next(1);
    CERASTES_CHECK(v >= 0);
    return 0;
}
