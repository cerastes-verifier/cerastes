#include <cerastes.h>
#include <stddef.h>
#include <new>
static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
[[cerastes::pure]] int peek() { new (&gx) int(5); return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
