#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
struct M { int k; [[cerastes::pure]] static int peek(); };
int M::peek() { return gx = 5; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
