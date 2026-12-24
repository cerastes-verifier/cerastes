#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);

[[cerastes::pure]] int peek() { struct D { int k; int v = (gx = 5); }; D d{.k = 1}; return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
