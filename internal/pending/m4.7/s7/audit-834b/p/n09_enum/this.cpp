#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
enum E : unsigned long { EE = __builtin_constant_p(&gx) ? (unsigned long)&gx : (unsigned long)&gx };
[[cerastes::pure]] int peek() { *(int *)EE = 5; return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
