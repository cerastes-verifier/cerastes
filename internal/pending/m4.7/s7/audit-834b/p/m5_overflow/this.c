#include <cerastes.h>
#include <stddef.h>

static int gx;
void tick(void)
    CERASTES_ENSURES(true);

[[cerastes::pure]] int peek(void) { return __builtin_add_overflow(2, 3, &gx); }
int main(void)
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
