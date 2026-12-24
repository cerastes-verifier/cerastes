#include <cerastes.h>
#include <stddef.h>
#include <typeinfo>
static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
struct V { virtual ~V(); }; extern V *q;
[[cerastes::pure]] int peek() { return typeid((gx = 5, *q)).name() != 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
