#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
struct SS { int k[2]; int *q[1]; };
[[cerastes::pure]] int peek() { const SS &s = {{1, 2}, {&gx}}; *s.q[0] = 5; return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
