#include <cerastes.h>
#include <stddef.h>
static int gx;
void tick(void)
    CERASTES_ENSURES(true);
static int *const cp = &(int){3};
[[cerastes::pure]] int peek(void) { *cp = 5; return 0; }
int main(void)
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
