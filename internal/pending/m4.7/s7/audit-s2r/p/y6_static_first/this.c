#include <cerastes.h>
#include <stddef.h>
[[cerastes::pure]] int peek(void) { return 0; }
static int gz;
void tick(void)
    CERASTES_ENSURES(true);
int main(void)
{
    gz = 3;
    tick();
    CERASTES_CHECK(gz == 3);
    return gz == 3 ? 0 : 1;
}
