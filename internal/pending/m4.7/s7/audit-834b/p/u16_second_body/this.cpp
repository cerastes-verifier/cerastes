#include <cerastes.h>
#include <stddef.h>
static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
[[cerastes::pure]] int one(int x) { return x; }
[[cerastes::pure]] int two(int x) { constexpr int k = 2; return x + k; }
[[cerastes::pure]] int peek() { int *p = &gx; *p = 5; return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
