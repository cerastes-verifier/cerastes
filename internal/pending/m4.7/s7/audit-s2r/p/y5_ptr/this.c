#include <cerastes.h>
#include <stddef.h>
[[cerastes::pure]] int peek(void) { extern int gz; int *p = &gz; *p = 5; return 0; }
int gz;
void tick(void)
    CERASTES_ENSURES(true);
int main(void)
{
    gz = 3;
    tick();
    CERASTES_CHECK(gz == 3);
    return gz == 3 ? 0 : 1;
}
