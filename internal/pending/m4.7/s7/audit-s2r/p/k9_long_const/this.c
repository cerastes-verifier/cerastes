#include <cerastes.h>
#include <stddef.h>
static int gx;
void tick(void)
    CERASTES_ENSURES(true);
static const long cl = 1;
[[cerastes::pure]] int peek(void) { int *p = &gx; *p = (int)cl + 4; return 0; }
int main(void)
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
