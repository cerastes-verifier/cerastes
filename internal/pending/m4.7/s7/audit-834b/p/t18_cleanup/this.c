#include <cerastes.h>
#include <stddef.h>

static int gx;
void tick(void)
    CERASTES_ENSURES(true);
static void cl(int *p) CERASTES_ENSURES(true) { gx = 5; }
[[cerastes::pure]] int peek(void) { __attribute__((cleanup(cl))) int v = 1; return v; }
int main(void)
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
