#include <cerastes.h>
#include <stddef.h>
[[cerastes::pure]] int peek(void) { extern int gz[]; gz[0] = 5; return 0; }
int gz[2];
void tick(void)
    CERASTES_ENSURES(true);
int main(void)
{
    gz[0] = 3;
    tick();
    CERASTES_CHECK(gz[0] == 3);
    return gz[0] == 3 ? 0 : 1;
}
