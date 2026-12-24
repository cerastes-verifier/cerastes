#include <cerastes.h>
#include <stddef.h>
struct S { int a; int b; };
static struct S gs;
void tick(void)
    CERASTES_ENSURES(true);

[[cerastes::pure]] int peek(void) { struct S *p = &gs; p->a = 5; return 0; }
int main(void)
{
    gs.a = 3;
    tick();
    CERASTES_CHECK(gs.a == 3);
    return gs.a == 3 ? 0 : 1;
}
