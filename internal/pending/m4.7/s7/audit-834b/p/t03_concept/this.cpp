#include <cerastes.h>
#include <stddef.h>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
template <class T> concept CC = requires(T t) { t = 5; };
[[cerastes::pure]] int peek(CC auto x) { return gx = 5; }
template int peek<int>(int);
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
