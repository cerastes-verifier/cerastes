#include <cerastes.h>
#include <arpa/inet.h>
#define htons_ 3
static int swap(int x)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
#define __bswap_16(x) 2
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return sizeof(htons(3)) == sizeof(short);
}
