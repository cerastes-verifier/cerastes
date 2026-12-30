#include <cerastes.h>
struct S { int x; int y; };
void n1(void)
{
    struct S s = {1, 2};
    int *a = &s.x;
    int *b = &s.y;
    [[cerastes::check(!(a < b))]];
}
