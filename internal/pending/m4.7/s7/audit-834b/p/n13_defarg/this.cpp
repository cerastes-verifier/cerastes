#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
[[cerastes::pure]] int peek2(int *p = &gx) { *p = 5; return 0; }
[[cerastes::pure]] int peek() { return peek2(); }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
