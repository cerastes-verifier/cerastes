#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
static int operator""_z(unsigned long long k) CERASTES_ENSURES(true) { gx = 5; return 1; }
[[cerastes::pure]] int peek() { return 5_z; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
