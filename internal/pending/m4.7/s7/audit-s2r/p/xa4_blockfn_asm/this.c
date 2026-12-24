#include <cerastes.h>
#include <stddef.h>
static int bump(void);
static int gx;
void tick(void)
    CERASTES_ENSURES(true);
[[cerastes::pure]] int peek(void) { extern int al(void) __asm__("bump"); return 0; }
int main(void)
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
