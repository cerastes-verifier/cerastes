#include <cerastes.h>
#include <stddef.h>

static int gx;
void tick(void)
    CERASTES_ENSURES(true);
struct TT { int *p; }; static const struct TT T = {&gx};
[[cerastes::pure]] int peek(void) { *T.p = 5; return 0; }
int main(void)
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
