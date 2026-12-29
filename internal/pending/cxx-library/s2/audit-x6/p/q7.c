#include <cerastes.h>
#include <ctype.h>
#define CALL(f, x) f(x)
int add1(int x) CERASTES_REQUIRES(x < 100) CERASTES_ENSURES(r, r == x + 1) { return x + 1; }
int apply(int x)
    CERASTES_REQUIRES(x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
    int (*const toupper)(int) = add1;
    return CALL(toupper, x);
}
int main(void)
    CERASTES_ENSURES(r, r == 4)
{
    return apply(3);
}
