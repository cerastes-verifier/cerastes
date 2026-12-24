#include <cerastes.h>
#include <stddef.h>
void tick(void)
    CERASTES_ENSURES(true);
static int gx;
[[cerastes::pure]] int peek(void)
{
    int *p = &gx;
    *p = 5;
    return 1;
}
int main(void)
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
