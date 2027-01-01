#include <cerastes.h>
int pong(int x);
int ping(int x)
CERASTES_REQUIRES(0 <= x && x < 10)
CERASTES_ENSURES(r, r == 77 && r == 78)
{
    return pong(x);
}
int pong(int x)
CERASTES_REQUIRES(0 <= x && x < 10)
CERASTES_ENSURES(r, r == 77 && r == 78)
{
    return ping(x);
}
int main(void)
{
    int v = 0;
    CERASTES_CHECK(v == 0);
    return 0;
}
