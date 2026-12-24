#include <cerastes.h>
#include <stddef.h>
#include <type_traits>
static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
struct T { int *p; };
[[cerastes::pure]] int peek() { auto *q = &std::integral_constant<int *, &gx>::value; **q = 5; return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
