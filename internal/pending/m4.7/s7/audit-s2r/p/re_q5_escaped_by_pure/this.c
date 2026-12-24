#include <cerastes.h>
#include <stddef.h>
void tick(void)
    CERASTES_ENSURES(1 == 1);
static int count(void)
    CERASTES_ENSURES(r, r == 3)
{
    static int n;
    n = 3;
    tick();
    CERASTES_CHECK(n == 3);
    int v = n;
    n = 0;
    return v;
}
[[cerastes::pure]] int peek(void)
{
    return count();
}
int main(void)
{
    return count() == 3 ? 0 : 1;
}
