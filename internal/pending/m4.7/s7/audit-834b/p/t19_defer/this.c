#include <cerastes.h>
#include <stddef.h>
static void cl(int *p);
static int gx;
void tick(void)
    CERASTES_ENSURES(true);
[[cerastes::pure]] int peek(void) { __attribute__((cleanup(cl))) int v; return 0; }
int main(void)
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
