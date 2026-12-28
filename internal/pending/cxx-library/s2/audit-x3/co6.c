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
int main(void)
    CERASTES_ENSURES(r, r == 4)
{
    handler *toupper = add1;
    return toupper(3);
}
