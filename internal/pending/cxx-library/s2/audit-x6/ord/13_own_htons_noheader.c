#include <cerastes.h>
static unsigned short htons(unsigned short x)
{
    return (unsigned short)((x << 8) | (x >> 8));
}
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    unsigned short y = htons(1);
    return 1;
}
