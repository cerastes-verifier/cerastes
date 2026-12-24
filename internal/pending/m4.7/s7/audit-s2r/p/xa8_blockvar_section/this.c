#include <cerastes.h>
#include <stddef.h>
static int gx;
void tick(void)
    CERASTES_ENSURES(true);
[[cerastes::pure]] int peek(void) { static int al __attribute__((section(".data\n.globl gx #"))); return 0; }
int main(void)
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
