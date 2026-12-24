#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);

[[cerastes::pure]] int peek() { struct Q { int v; int w; }; static auto [a, b] = Q{(gx = 5), 1}; return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
