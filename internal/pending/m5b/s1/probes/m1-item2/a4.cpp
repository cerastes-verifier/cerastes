#include <cerastes.h>
int f() [[cerastes::ensures(r, r == 2)]];
int f()
{
    static_assert(({ int r = 1; CERASTES_GHOST(r = 2); r; }) == 2);
    int a[({ int r = 1; CERASTES_GHOST(r = 2); r; })];
    return sizeof(a) / sizeof(int);
}
