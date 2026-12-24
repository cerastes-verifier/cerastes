#include <cerastes.h>
#include <stddef.h>

static int gx;
void tick(void)
    CERASTES_ENSURES(true);

[[cerastes::pure]] int peek(void) { int **q = (static int *[2]){[1] = &gx}; *q[1] = 5; return 0; }
int main(void)
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
