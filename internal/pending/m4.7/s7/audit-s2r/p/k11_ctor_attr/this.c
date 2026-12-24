#include <cerastes.h>
#include <stddef.h>
static int gx;
void tick(void)
    CERASTES_ENSURES(true);
__attribute__((constructor)) [[cerastes::pure]] int init(void) { return 0; }
[[cerastes::pure]] int peek(void) {  return 0; }
int main(void)
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
