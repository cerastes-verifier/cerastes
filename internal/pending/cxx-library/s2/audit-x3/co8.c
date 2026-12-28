#include <cerastes.h>
#include <ctype.h>
typedef int handler(int x)
    CERASTES_REQUIRES(x < 100)
    CERASTES_ENSURES(r, r == x + 1);
static int add1(int x)
    CERASTES_REQUIRES(x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
    return x + 1;
}
static int apply(handler *tolower, int v)
    CERASTES_REQUIRES(v < 100)
    CERASTES_ENSURES(r, r == v + 1)
{
    return tolower(v);
}
int main(void)
    CERASTES_ENSURES(r, r == 4)
{
    return apply(add1, 3);
}
