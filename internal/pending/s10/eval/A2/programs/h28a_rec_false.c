#include <cerastes.h>
int spin(int x)
CERASTES_REQUIRES(0 <= x && x < 10)
CERASTES_ENSURES(r, r == 77 && r == 78)
{
    return spin(x);
}
int main(void)
{
    int t[2] = {1, 2};
    int v = 0;
    if (t[0] == 5)
    {
        v = spin(1);
    }
    CERASTES_CHECK(v == 0);
    return 0;
}
