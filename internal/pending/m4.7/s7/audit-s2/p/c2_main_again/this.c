#include <cerastes.h>
#include <stddef.h>
void tick(void)
    CERASTES_ENSURES(1 == 1);
int main(void)
{
    static int s;
    s = 3;
    tick();
    CERASTES_CHECK(s == 3);
    int v = s;
    s = 0;
    return v == 3 ? 0 : 1;
}
