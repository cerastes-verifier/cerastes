#include <cerastes.h>
#include <stddef.h>
static int ga[2];
extern "C" void tick()
    CERASTES_ENSURES(true);
static auto &[ba, bb] = ga;
[[cerastes::pure]] int peek() { ba = 5; return 0; }
int main()
{
    ga[0] = 3;
    tick();
    CERASTES_CHECK(ga[0] == 3);
    return ga[0] == 3 ? 0 : 1;
}
