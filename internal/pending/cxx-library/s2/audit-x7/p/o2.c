#include <cerastes.h>
#include <arpa/inet.h>
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
#define my__bswap_16(x) 2
#define myhtons(x) 1
#define W(x) CAT(my, x)
#define NAME(x) x(3)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return W(NAME(htons));
}
