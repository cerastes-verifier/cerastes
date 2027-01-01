#include <cerastes.h>
int counter(void)
CERASTES_ENSURES(r, 0 <= r && r <= 100)
{
    static int n = 0;
    if (n < 100)
    {
        n = n + 1;
    }
    return n;
}
int main(void)
{
    int a = counter();
    if (a == 1)
    {
        main();
        int b = counter();
        CERASTES_CHECK(b == 2);
    }
    return 0;
}
