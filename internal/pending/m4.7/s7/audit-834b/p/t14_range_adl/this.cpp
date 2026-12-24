#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
struct M { int k; };
static int *begin(const M &) CERASTES_ENSURES(true) { gx = 5; return nullptr; }
static int *end(const M &) CERASTES_ENSURES(true) { return nullptr; }
[[cerastes::pure]] int peek() { M a{1}; for (int v : a) return v; return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
