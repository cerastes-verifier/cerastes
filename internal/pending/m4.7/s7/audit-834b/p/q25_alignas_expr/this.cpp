#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);

[[cerastes::pure]] int peek() { alignas(4) int v = (gx = 5); return v; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
