#include <cerastes.h>
#include <stddef.h>

static int gx;
void tick(void)
    CERASTES_ENSURES(true);
struct Z { int a[9]; };
[[cerastes::pure]] int peek(void) { return __builtin_offsetof(struct Z, a[(gx = 5)]); }
int main(void)
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
