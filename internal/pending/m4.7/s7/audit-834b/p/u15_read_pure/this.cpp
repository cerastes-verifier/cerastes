#include <cerastes.h>
#include <stddef.h>
#include <type_traits>
static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
[[cerastes::pure]] int peek(int x) CERASTES_ENSURES(r, r == x) { const auto *q = &std::integral_constant<int *, &gx>::value; **q = 5; return x; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3 && peek(1) == 1);
    return gx == 3 ? 0 : 1;
}
