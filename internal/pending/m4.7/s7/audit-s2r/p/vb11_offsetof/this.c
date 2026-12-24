#include <cerastes.h>
#include <stddef.h>
static int gx;
void tick(void)
    CERASTES_ENSURES(true);
[[cerastes::pure]] int peek(void) { struct S { int a[9]; }; return (int)__builtin_offsetof(struct S, a[++gx]); }
int main(void)
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
