#include <cerastes.h>
struct Q { int a; int b; int c; int d; };
int main(void)
{
    struct Q v[2] = {{0, 2, 4, 6}, {0, 2, 4, 6}};
    int i = 1;
    int n = 0;
    CERASTES_INVARIANT(0 <= n && n <= 1 && 1 <= i && i <= 2)
    CERASTES_DECREASES(1 - n)
    while (n < 1)
    {
        v[0].d = 9;
        CERASTES_INVARIANT(1 <= i && i <= 2 && n == 0)
        CERASTES_DECREASES(2 - i)
        while (i < 2) { v[i].a = 5; v[i].b = 5; v[i].c = 5; v[i].d = 5; i++; }
        n++;
    }
    CERASTES_CHECK(v[0].a == 0);
    return 0;
}
