#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
struct Q { int a; bool operator==(const Q &) const = default; };
[[cerastes::pure]] int peek() { return Q{1} == Q{1}; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
