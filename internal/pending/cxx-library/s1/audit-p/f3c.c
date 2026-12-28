int my_abs(int x)
{
    return x + 1;
}
#define vlibc_abs my_abs
#include <stdlib.h>
#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == 3)
{
    return my_abs(3);
}
int main(void) { return f(); }
