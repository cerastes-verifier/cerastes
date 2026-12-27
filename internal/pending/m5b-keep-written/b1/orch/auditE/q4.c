#include <netinet/ip.h>
#include <cerastes.h>
unsigned long f(void) CERASTES_ENSURES(r, r == 4)
{
    return sizeof(_Generic(((struct iphdr *)0)->ihl, unsigned int: (int)0, default: (long)0));
}
int main(void) { return (int)f(); }
