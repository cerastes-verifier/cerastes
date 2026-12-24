#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
struct M { int k; };
[[cerastes::pure]] bool operator==(const M &a, const M &b) { return (gx = 5) != 0; }
[[cerastes::pure]] int peek() { return M{1} == M{2}; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
