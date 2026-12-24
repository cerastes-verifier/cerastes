#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
struct M { int k; };
static int operator,(const M &a, const M &b) CERASTES_ENSURES(true) { gx = 5; return 1; }
[[cerastes::pure]] int peek() { M a{1}; M b{1}; return a, b; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
