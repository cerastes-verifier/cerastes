#include <cerastes.h>
#include <ctype.h>
static int add1(int x)
    CERASTES_REQUIRES(x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{ return x + 1; }
int main(void)
    CERASTES_ENSURES(r, r == 4)
{
    int (*toupper)(int) = add1;
    return toupper(3);
}
