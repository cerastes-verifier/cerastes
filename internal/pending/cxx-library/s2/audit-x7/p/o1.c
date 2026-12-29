#include <cerastes.h>
#include <arpa/inet.h>
#define C2(a, b) a##b
#define F(x) C2(my, x)
#define my__bswap_16(x) 2
#define myhtons(x) 1
#define H htons
#define G() F
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return G()(H)(3);
}
