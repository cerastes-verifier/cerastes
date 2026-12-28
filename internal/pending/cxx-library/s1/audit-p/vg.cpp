#include <cstdlib>
int vlibc_free = 3;
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 3)
{
    return vlibc_free;
}
int main() { return f(); }
