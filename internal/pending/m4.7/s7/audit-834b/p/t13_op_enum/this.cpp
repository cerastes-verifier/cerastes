#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
enum class E { a, b };
static E operator|(E a, E b) CERASTES_ENSURES(true) { gx = 5; return a; }
[[cerastes::pure]] int peek() { return (int)(E::a | E::b); }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
