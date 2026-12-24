#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
namespace N { namespace { constexpr int *ic = &gx; } }
[[cerastes::pure]] int peek() { int *const *q = &N::ic; **q = 5; return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
