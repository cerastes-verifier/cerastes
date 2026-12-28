#include <cerastes.h>
#include <arpa/inet.h>
#define P2(x) defined x
#define H2 P2(htons)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if H2
    return 2;
#else
    return 1;
#endif
}
