// expect: verified
#include <cerastes.h>
int f(const int a);
int f(const int a)
{
    const int x = 3;
    int y = 1;
    int *const p = &y;
    *p = 2;
    CERASTES_CHECK(x == 3 && y == 2);
    return a;
}
