#include <cerastes.h>
#include <stddef.h>
static int ga[2];
void tick(void)
    CERASTES_ENSURES(true);

[[cerastes::pure]] int peek(void) { int *p = &ga[1]; p[-1] = 5; return 0; }
int main(void)
{
    ga[0] = 3;
    tick();
    CERASTES_CHECK(ga[0] == 3);
    return ga[0] == 3 ? 0 : 1;
}
