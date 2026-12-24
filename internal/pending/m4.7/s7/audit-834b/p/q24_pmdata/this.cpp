#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
struct SS { int k; };
[[cerastes::pure]] int peek() { int SS::*pm = &SS::k; SS *s = reinterpret_cast<SS *>(&gx); s->*pm = 5; return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
