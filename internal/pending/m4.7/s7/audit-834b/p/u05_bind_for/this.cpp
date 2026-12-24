#include <cerastes.h>
#include <stddef.h>
struct S { int a; int b; };
static S ga[1];
extern "C" void tick()
    CERASTES_ENSURES(true);

[[cerastes::pure]] int peek() { for (auto &[a, b] : ga) a = 5; return 0; }
int main()
{
    ga[0].a = 3;
    tick();
    CERASTES_CHECK(ga[0].a == 3);
    return ga[0].a == 3 ? 0 : 1;
}
