#include <string.h>
#include <cerastes.h>
void tick(void)
    CERASTES_ENSURES(1 == 1);
void where(void)
{
    static char s[4];
    tick();
    strcpy(s, "a");
}
