#include <cstdlib>
#include <cerastes.h>
int vlibc_abs(long) CERASTES_ENSURES(r, r == 7)
{
    return 7;
}
int f() CERASTES_ENSURES(r, r == 1)
{
    return vlibc_abs(1);
}
int main() { return f(); }
