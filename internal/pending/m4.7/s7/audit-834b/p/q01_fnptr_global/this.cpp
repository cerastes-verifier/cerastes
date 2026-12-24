#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
static int *kk() CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static int *(*hh)() = kk;
[[cerastes::pure]] int peek() { return (*hh)() != nullptr; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
