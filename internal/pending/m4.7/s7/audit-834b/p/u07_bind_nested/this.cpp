#include <cerastes.h>
#include <stddef.h>
struct S { int a; int b; };
static S gs;
extern "C" void tick()
    CERASTES_ENSURES(true);

[[cerastes::pure]] int peek() { { { auto &[a, b] = gs; { a = 5; } } } return 0; }
int main()
{
    gs.a = 3;
    tick();
    CERASTES_CHECK(gs.a == 3);
    return gs.a == 3 ? 0 : 1;
}
