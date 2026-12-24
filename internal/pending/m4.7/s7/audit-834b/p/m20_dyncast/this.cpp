#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
struct V { int a; };
[[cerastes::pure]] int peek() { int V::*pm = &V::a; V v{1}; v.*pm = 2; int *z = &gx; *z = 5; return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
