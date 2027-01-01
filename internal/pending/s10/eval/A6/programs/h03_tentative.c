#include <cerastes.h>
int g;
int g = 3;
int a[2] = {[0] = 1, [0] = 2};
struct S { int x; int y; };
struct S s = {.x = 1, .x = 2};
int main(void)
{
    CERASTES_CHECK(g == 3);
    CERASTES_CHECK(a[0] == 2);
    CERASTES_CHECK(s.x == 2);
    CERASTES_CHECK(a[1] == 0 && s.y == 0);
    return 0;
}
